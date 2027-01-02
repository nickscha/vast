#ifndef VAST_STAMP_H
#define VAST_STAMP_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h"               /* Basic types (u8, u32, ...)           */
#include "vast.h"                     /* Platform memory struct               */
#include "vast_state.h"               /* Vast state struct                    */
#include "vast_math_linear_algebra.h" /* Vectors/Matrices                     */

/* #############################################################################
 * # [SECTION] Stamp Datatypes & Structs
 * #############################################################################
 */
typedef enum vast_stamp_type
{
    VAST_STAMP_TYPE_RAISE_DIG,
    VAST_STAMP_TYPE_FLATTEN,
    VAST_STAMP_TYPE_SLOPE

} vast_stamp_type;

typedef struct vast_stamp
{
    vast_stamp_type type;

    f32 world_center_x; /* The world center position x of this stamp  */
    f32 world_center_z; /* The world center position y of this stamp  */
    f32 radius;         /* The maximum radius that this stamp affects */

    /* RAISE / DIG: magnitude (>= 0.0f); DIG subtracts, RAISE adds
     * FLATTEN    : target world Y height.
     */
    f32 value;

    /* Slope */
    f32 start_x;
    f32 start_z;
    f32 start_height;
    f32 end_x;
    f32 end_z;
    f32 end_height;
    f32 half_width; /* Total outer half-width of the ramp including edge blend */
    f32 core_ratio; /* 0.6f = inner 60% of half_width is full weight */

} vast_stamp;

/* TODO(nickscha): Temporary for testing. Should be in the state struct */
#define VAST_STAMP_MAX 1024
static vast_stamp vast_stamps[VAST_STAMP_MAX];
static u32 vast_stamps_count = 0;

/* #############################################################################
 * # [SECTION] Stamp System
 * #############################################################################
 */
VAST_API VAST_INLINE f32 vast_wrap_deltaf(f32 delta, f32 world_span)
{
    f32 half_span;

    if (world_span <= 0.0f)
    {
        return delta;
    }

    half_span = world_span * 0.5f;

    delta -= world_span * vast_floorf((delta + half_span) / world_span);

    return delta;
}

VAST_API VAST_INLINE f32 vast_plateau_edge_weight(f32 dist, f32 inner_r, f32 outer_r)
{
    f32 denom = outer_r - inner_r;
    f32 edge_t;

    if (dist <= inner_r)
    {
        return 1.0f;
    }

    if (denom <= 0.00001f)
    {
        return 0.0f;
    }

    edge_t = (dist - inner_r) / denom;

    if (edge_t >= 1.0f)
    {
        return 0.0f;
    }

    return 0.5f * (1.0f + vast_cosf(edge_t * VAST_PI));
}

VAST_API VAST_INLINE void vast_accumulate_flatten_weight(f32 *texel_rgb, f32 weight, f32 target_h)
{
    f32 prev_w;
    f32 next_w;
    f32 prev_target;

    if (weight <= 0.0f)
    {
        return;
    }

    prev_w = texel_rgb[1];
    next_w = prev_w + weight;
    prev_target = texel_rgb[2];

    if (next_w > 0.00001f)
    {
        texel_rgb[2] = (prev_target * prev_w + target_h * weight) / next_w;
    }

    texel_rgb[1] = vast_minf(next_w, 1.0f);
}

VAST_API VAST_INLINE i32 vast_stamp_in_tile_bounds(vast_tiles *tiles, u32 tile_index, vast_stamp *stamp)
{
    f32 tile_size;
    f32 half_tile;
    f32 world_span;
    f32 tile_cx;
    f32 tile_cz;
    f32 dx;
    f32 dz;
    f32 ext_x;
    f32 ext_z;
    f32 outside_x;
    f32 outside_z;

    if (!tiles || !stamp || tile_index >= VAST_TILES_TOTAL)
    {
        return 0;
    }

    tile_size = tiles->world_size;
    half_tile = tile_size * 0.5f;
    world_span = (f32)VAST_TILES_PER_SIDE * tile_size;
    tile_cx = (f32)tiles->tile_x[tile_index] * tile_size;
    tile_cz = (f32)tiles->tile_z[tile_index] * tile_size;

    if (stamp->type == VAST_STAMP_TYPE_SLOPE)
    {
        f32 hw = (stamp->half_width > 0.0f) ? stamp->half_width : stamp->radius;

        if (hw <= 0.0f)
        {
            return 0;
        }

        dx = vast_absf(vast_wrap_deltaf(0.5f * (stamp->start_x + stamp->end_x) - tile_cx, world_span));
        dz = vast_absf(vast_wrap_deltaf(0.5f * (stamp->start_z + stamp->end_z) - tile_cz, world_span));
        ext_x = 0.5f * vast_absf(stamp->end_x - stamp->start_x) + hw;
        ext_z = 0.5f * vast_absf(stamp->end_z - stamp->start_z) + hw;

        outside_x = vast_maxf(dx - (half_tile + ext_x), 0.0f);
        outside_z = vast_maxf(dz - (half_tile + ext_z), 0.0f);

        return (outside_x <= 0.0f && outside_z <= 0.0f) ? 1 : 0;
    }

    if (stamp->radius <= 0.0f)
    {
        return 0;
    }

    dx = vast_absf(vast_wrap_deltaf(stamp->world_center_x - tile_cx, world_span));
    dz = vast_absf(vast_wrap_deltaf(stamp->world_center_z - tile_cz, world_span));

    outside_x = vast_maxf(dx - half_tile, 0.0f);
    outside_z = vast_maxf(dz - half_tile, 0.0f);

    if (outside_x > stamp->radius || outside_z > stamp->radius)
    {
        return 0;
    }

    return ((outside_x * outside_x + outside_z * outside_z) <= (stamp->radius * stamp->radius)) ? 1 : 0;
}

VAST_API VAST_INLINE u8 vast_stamp_fill_for_tile(
    vast_platform_state *platform_state,
    vast_state *state,
    u32 tile_index,
    u32 stamp_core_size,
    u32 stamp_gutter_size,
    f32 *stamp_texture_data)
{
    f32 tile_world_size;
    f32 tile_world_x;
    f32 tile_world_z;
    f32 world_span;
    f32 inv_core_denom;
    f32 tile_origin_offset;

    i32 stamp_texture_size;
    i32 total_floats;
    i32 idx;

    u32 stamp_index;
    u8 stamp_applied_for_tile = 0;

    (void)platform_state;

    if (!state || !stamp_texture_data || stamp_core_size < 2u || tile_index >= VAST_TILES_TOTAL)
    {
        return 0;
    }

    tile_world_size = state->tiles.world_size;
    tile_world_x = (f32)state->tiles.tile_x[tile_index] * tile_world_size;
    tile_world_z = (f32)state->tiles.tile_z[tile_index] * tile_world_size;
    world_span = (f32)VAST_TILES_PER_SIDE * tile_world_size;
    inv_core_denom = 1.0f / (f32)(stamp_core_size - 1u);
    tile_origin_offset = -0.5f * tile_world_size;

    stamp_texture_size = (i32)(stamp_core_size + stamp_gutter_size * 2u);
    total_floats = stamp_texture_size * stamp_texture_size * 3;

    for (idx = 0; idx < total_floats; ++idx)
    {
        stamp_texture_data[idx] = 0.0f;
    }

    for (stamp_index = 0u; stamp_index < vast_stamps_count; ++stamp_index)
    {
        vast_stamp *stamp = &vast_stamps[stamp_index];
        f32 r = stamp->radius;
        f32 inv_r = (r > 0.00001f) ? (1.0f / r) : 0.0f;
        f32 r_sq = r * r;
        f32 seg_x = stamp->end_x - stamp->start_x;
        f32 seg_z = stamp->end_z - stamp->start_z;
        f32 seg_len_sq = seg_x * seg_x + seg_z * seg_z;
        f32 outer_w = (stamp->half_width > 0.0f) ? stamp->half_width : stamp->radius;
        f32 inner_w = outer_w * 0.6f;
        i32 sz;

        if (!vast_stamp_in_tile_bounds(&state->tiles, tile_index, stamp))
        {
            continue;
        }

        stamp_applied_for_tile = 1;

        for (sz = 0; sz < stamp_texture_size; ++sz)
        {
            f32 v = (f32)(sz - (i32)stamp_gutter_size) * inv_core_denom;
            f32 wz = tile_world_z + tile_origin_offset + v * tile_world_size;
            i32 sx;

            for (sx = 0; sx < stamp_texture_size; ++sx)
            {
                f32 u = (f32)(sx - (i32)stamp_gutter_size) * inv_core_denom;
                f32 wx = tile_world_x + tile_origin_offset + u * tile_world_size;
                f32 *texel = &stamp_texture_data[(sz * stamp_texture_size + sx) * 3];

                if (stamp->type == VAST_STAMP_TYPE_SLOPE)
                {
                    f32 dx;
                    f32 dz;
                    f32 t = 0.0f;
                    f32 perp_dx;
                    f32 perp_dz;
                    f32 perp_dist;

                    if (outer_w <= 0.00001f)
                    {
                        continue;
                    }

                    dx = vast_wrap_deltaf(wx - stamp->start_x, world_span);
                    dz = vast_wrap_deltaf(wz - stamp->start_z, world_span);

                    if (seg_len_sq > 0.00001f)
                    {
                        t = vast_clampf((dx * seg_x + dz * seg_z) / seg_len_sq, 0.0f, 1.0f);
                    }

                    perp_dx = dx - seg_x * t;
                    perp_dz = dz - seg_z * t;
                    perp_dist = vast_sqrtf(perp_dx * perp_dx + perp_dz * perp_dz);

                    if (perp_dist < outer_w)
                    {
                        f32 w_slope = vast_plateau_edge_weight(perp_dist, inner_w, outer_w);
                        f32 target_h = vast_lerpf(stamp->start_height, stamp->end_height, t);
                        vast_accumulate_flatten_weight(texel, w_slope, target_h);
                    }
                }
                else
                {
                    f32 dx = vast_wrap_deltaf(wx - stamp->world_center_x, world_span);
                    f32 dz = vast_wrap_deltaf(wz - stamp->world_center_z, world_span);
                    f32 dist_sq = dx * dx + dz * dz;
                    f32 dist;

                    if (dist_sq >= r_sq)
                    {
                        continue;
                    }

                    dist = vast_sqrtf(dist_sq);

                    if (stamp->type == VAST_STAMP_TYPE_RAISE_DIG)
                    {
                        f32 falloff = 0.5f * (1.0f + vast_cosf((dist * inv_r) * VAST_PI));
                        if (falloff > 0.0f)
                        {
                            texel[0] += stamp->value * falloff;
                        }
                    }
                    else
                    {
                        f32 w_flat = vast_plateau_edge_weight(dist, r * 0.6f, r);
                        vast_accumulate_flatten_weight(texel, w_flat, stamp->value);
                    }
                }
            }
        }
    }

    return stamp_applied_for_tile;
}

/* #############################################################################
 * # [SECTION] Stamp OpenGL Setup
 * #############################################################################
 */
VAST_API VAST_INLINE void vast_stamp_initialize(vast_platform_state *platform_state, vast_state *state)
{
    static u8 stamp_tex_initialized = 0;

    if (!stamp_tex_initialized)
    {
        vast_opengl_api *gl = &platform_state->graphics.opengl;

        gl->glGenTextures(1, &state->stamp_texture_id);
        gl->glBindTexture(GL_TEXTURE_2D, state->stamp_texture_id);
        gl->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB32F, state->stamp_texture_size, state->stamp_texture_size, 0, GL_RGB, GL_FLOAT, VAST_NULL);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        state->memory_vram_texture_usage += (u32)(state->stamp_texture_size * state->stamp_texture_size * 12);

        state->stamp_buf_bytes = (u32)(state->stamp_texture_size * state->stamp_texture_size * 3 * (i32)sizeof(f32));
        state->stamp_buf = (f32 *)vast_memory_allocate(&state->memory_region_permanent, state->stamp_buf_bytes);

        stamp_tex_initialized = 1;
    }

    /* Test stamps */
    {
        vast_stamp stamp_delta = {0};
        vast_stamp stamp_flatten = {0};
        vast_stamp stamp_slope = {0};

        stamp_delta.type = VAST_STAMP_TYPE_RAISE_DIG;
        stamp_delta.world_center_x = 80.0f;
        stamp_delta.world_center_z = 0.0f;
        stamp_delta.radius = 100.0f;
        stamp_delta.value = state->stamp_strength;

        stamp_flatten.type = VAST_STAMP_TYPE_FLATTEN;
        stamp_flatten.world_center_x = 240.0f;
        stamp_flatten.world_center_z = 0.0f;
        stamp_flatten.radius = 80.0f;
        stamp_flatten.value = state->stamp_strength; /* Target height */

        stamp_slope.type = VAST_STAMP_TYPE_SLOPE;
        stamp_slope.start_x = -100.0f;
        stamp_slope.start_z = 0.0f;
        stamp_slope.start_height = 5.0f;
        stamp_slope.end_x = -100.0f;
        stamp_slope.end_z = -100.0f;
        stamp_slope.end_height = state->stamp_strength;
        stamp_slope.half_width = 18.0f;
        stamp_slope.core_ratio = 0.6f;

        vast_stamps[0] = stamp_delta;
        vast_stamps[1] = stamp_flatten;
        vast_stamps[2] = stamp_slope;
        vast_stamps_count = 3;
    }
}

#endif /* VAST_STAMP_H */
