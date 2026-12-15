#ifndef VAST_TILE_RENDERER_H
#define VAST_TILE_RENDERER_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h"               /* Basic types (u8, u32, ...)    */
#include "vast_assets.h"              /* Asset Loading                 */
#include "vast_tiles.h"               /* Platform State                */
#include "vast_state.h"               /* Vast state struct             */
#include "vast_string_builder.h"      /* String printing               */
#include "vast_ppm.h"                 /* PPM P6 writer for textures    */
#include "vast_svg.h"                 /* SVG Generation                */
#include "vast_profiler.h"            /* Profiler metrics              */
#include "vast_tiles.h"               /* Toriodal Tiling Grid logic    */
#include "vast_camera.h"              /* Camera                        */
#include "vast_geometry.h"            /* Calc. Grid with Skirts        */
#include "vast_math_linear_algebra.h" /* Linear Algebra                */
#include "vast_opengl_api.h"          /* OpenGL Flags                  */

/* #############################################################################
 * # [SECTION] Structs and Data
 * #############################################################################
 */
typedef struct vast_tile_instance_data
{
    f32 offset_x;
    f32 offset_z;
    f32 texture_array_layer;
    f32 is_dirty;
    f32 transition_factor;

} vast_tile_instance_data;

/* #############################################################################
 * # [SECTION] Material Shader
 * #############################################################################
 */
VAST_API void vast_tile_shader_noisemap_load(vast_platform_state *platform_state, vast_state *state, vast_shader_noisemap *material_shader)
{
    vast_asset asset_vertex = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_VERT_BASE);
    vast_asset asset_fragment = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_FRAG_NOISEMAP);

    if (!asset_vertex.data || !asset_fragment.data)
    {
        return;
    }

    if (!opengl_shader_load(platform_state, &material_shader->header, (s8 *)asset_vertex.data, (s8 *)asset_fragment.data))
    {
        platform_state->api.io_print("Cannot compile noisemap shaders!\n");
    }
}

/* #############################################################################
 * # [SECTION] Stamp System prototype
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

VAST_API VAST_INLINE i32 vast_stamp_in_tile_bounds(vast_tiles *tiles, u32 tile_index, vast_stamp *stamp)
{
    f32 tile_size;
    f32 half_tile;
    f32 world_span;
    f32 tile_cx;
    f32 tile_cz;
    f32 dx;
    f32 dz;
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
        f32 seg_mid_x;
        f32 seg_mid_z;
        f32 half_ext_x;
        f32 half_ext_z;

        if (hw <= 0.0f)
        {
            return 0;
        }

        seg_mid_x = 0.5f * (stamp->start_x + stamp->end_x);
        seg_mid_z = 0.5f * (stamp->start_z + stamp->end_z);
        half_ext_x = 0.5f * vast_absf(stamp->end_x - stamp->start_x) + hw;
        half_ext_z = 0.5f * vast_absf(stamp->end_z - stamp->start_z) + hw;

        dx = seg_mid_x - tile_cx;

        if (world_span > 0.0f)
        {
            while (dx > world_span * 0.5f)
            {
                dx -= world_span;
            }

            while (dx < -world_span * 0.5f)
            {
                dx += world_span;
            }
        }

        dz = seg_mid_z - tile_cz;

        if (world_span > 0.0f)
        {
            while (dz > world_span * 0.5f)
            {
                dz -= world_span;
            }

            while (dz < -world_span * 0.5f)
            {
                dz += world_span;
            }
        }

        if (dx < 0.0f)
        {
            dx = -dx;
        }

        if (dz < 0.0f)
        {
            dz = -dz;
        }

        outside_x = vast_maxf(dx - (half_tile + half_ext_x), 0.0f);
        outside_z = vast_maxf(dz - (half_tile + half_ext_z), 0.0f);

        return (outside_x <= 0.0f && outside_z <= 0.0f) ? 1 : 0;
    }

    {
        f32 r = stamp->radius;

        if (r <= 0.0f)
        {
            return 0;
        }

        dx = stamp->world_center_x - tile_cx;

        if (world_span > 0.0f)
        {
            while (dx > world_span * 0.5f)
            {
                dx -= world_span;
            }

            while (dx < -world_span * 0.5f)
            {
                dx += world_span;
            }
        }

        dz = stamp->world_center_z - tile_cz;

        if (world_span > 0.0f)
        {
            while (dz > world_span * 0.5f)
            {
                dz -= world_span;
            }

            while (dz < -world_span * 0.5f)
            {
                dz += world_span;
            }
        }

        if (dx < 0.0f)
        {
            dx = -dx;
        }

        if (dz < 0.0f)
        {
            dz = -dz;
        }

        outside_x = vast_maxf(dx - half_tile, 0.0f);
        outside_z = vast_maxf(dz - half_tile, 0.0f);

        if (outside_x > r || outside_z > r)
        {
            return 0;
        }

        return ((outside_x * outside_x + outside_z * outside_z) <= (r * r)) ? 1 : 0;
    }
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
    f32 world_span_x;
    f32 world_span_z;
    f32 inv_core_denom;

    i32 stamp_texture_size;
    i32 total_texels;
    i32 total_floats;
    i32 float_idx;

    u32 stamp_index;
    u8 stamp_applied_for_tile = 0;

    (void)platform_state;

    if (!state || !stamp_texture_data || stamp_core_size < 2u || tile_index >= VAST_TILES_TOTAL)
    {
        return stamp_applied_for_tile;
    }

    tile_world_size = state->tiles.world_size;
    tile_world_x = (f32)state->tiles.tile_x[tile_index] * tile_world_size;
    tile_world_z = (f32)state->tiles.tile_z[tile_index] * tile_world_size;

    world_span_x = (f32)VAST_TILES_PER_SIDE * tile_world_size;
    world_span_z = (f32)VAST_TILES_PER_SIDE * tile_world_size;
    inv_core_denom = 1.0f / (f32)(stamp_core_size - 1u);

    stamp_texture_size = (i32)(stamp_core_size + stamp_gutter_size * 2u);
    total_texels = stamp_texture_size * stamp_texture_size;
    total_floats = total_texels * 3;

    for (float_idx = 0; float_idx < total_floats; ++float_idx)
    {
        stamp_texture_data[float_idx] = 0.0f;
    }

    for (stamp_index = 0u; stamp_index < vast_stamps_count; ++stamp_index)
    {
        vast_stamp *stamp = &vast_stamps[stamp_index];
        i32 sz;

        if (!vast_stamp_in_tile_bounds(&state->tiles, tile_index, stamp))
        {
            continue;
        }

        stamp_applied_for_tile = 1;

        for (sz = 0; sz < stamp_texture_size; ++sz)
        {
            f32 v = (f32)(sz - (i32)stamp_gutter_size) * inv_core_denom;
            f32 wz = tile_world_z + (v - 0.5f) * tile_world_size;
            i32 sx;

            for (sx = 0; sx < stamp_texture_size; ++sx)
            {
                f32 u = (f32)(sx - (i32)stamp_gutter_size) * inv_core_denom;
                f32 wx = tile_world_x + (u - 0.5f) * tile_world_size;
                i32 out_base = (sz * stamp_texture_size + sx) * 3;

                if (stamp->type == VAST_STAMP_TYPE_RAISE_DIG || stamp->type == VAST_STAMP_TYPE_FLATTEN)
                {
                    f32 r = stamp->radius;
                    f32 inv_radius = (r > 0.00001f) ? (1.0f / r) : 0.0f;
                    f32 r_sq = r * r;
                    f32 dx = wx - stamp->world_center_x;
                    f32 dz = wz - stamp->world_center_z;
                    f32 dist_sq;
                    f32 dist;

                    if (world_span_x > 0.0f)
                    {
                        while (dx > world_span_x * 0.5f)
                        {
                            dx -= world_span_x;
                        }

                        while (dx < -world_span_x * 0.5f)
                        {
                            dx += world_span_x;
                        }
                    }

                    if (world_span_z > 0.0f)
                    {
                        while (dz > world_span_z * 0.5f)
                        {
                            dz -= world_span_z;
                        }

                        while (dz < -world_span_z * 0.5f)
                        {
                            dz += world_span_z;
                        }
                    }

                    dist_sq = dx * dx + dz * dz;

                    if (dist_sq >= r_sq)
                    {
                        continue;
                    }

                    dist = vast_sqrtf(dist_sq);

                    if (stamp->type == VAST_STAMP_TYPE_RAISE_DIG)
                    {
                        f32 t = dist * inv_radius;
                        f32 falloff = 0.5f * (1.0f + vast_cosf(t * 3.14159265f));

                        if (falloff > 0.0f)
                        {
                            stamp_texture_data[out_base + 0] += stamp->value * falloff;
                        }
                    }
                    else
                    {
                        f32 inner_r = r * 0.6f;
                        f32 w_flat = 1.0f;

                        if (dist > inner_r)
                        {
                            f32 denom = r - inner_r;
                            f32 edge_t = (denom > 0.00001f) ? ((dist - inner_r) / denom) : 1.0f;

                            if (edge_t >= 1.0f)
                            {
                                w_flat = 0.0f;
                            }
                            else
                            {
                                w_flat = 0.5f * (1.0f + vast_cosf(edge_t * 3.14159265f));
                            }
                        }

                        if (w_flat > 0.0f)
                        {
                            f32 prev_w = stamp_texture_data[out_base + 1];
                            f32 next_w = prev_w + w_flat;
                            f32 prev_target = stamp_texture_data[out_base + 2];

                            if (next_w > 0.00001f)
                            {
                                stamp_texture_data[out_base + 2] = (prev_target * prev_w + stamp->value * w_flat) / next_w;
                            }

                            stamp_texture_data[out_base + 1] = (next_w < 1.0f) ? next_w : 1.0f;
                        }
                    }
                }
                else if (stamp->type == VAST_STAMP_TYPE_SLOPE)
                {
                    f32 dx = wx - stamp->start_x;
                    f32 dz = wz - stamp->start_z;
                    f32 seg_x = stamp->end_x - stamp->start_x;
                    f32 seg_z = stamp->end_z - stamp->start_z;
                    f32 seg_len_sq = seg_x * seg_x + seg_z * seg_z;
                    f32 t = 0.0f;
                    f32 perp_dx;
                    f32 perp_dz;
                    f32 perp_dist;
                    f32 outer_w = (stamp->half_width > 0.0f) ? stamp->half_width : stamp->radius;
                    f32 inner_w;
                    f32 w_slope = 1.0f;

                    if (outer_w <= 0.00001f)
                    {
                        continue;
                    }

                    if (world_span_x > 0.0f)
                    {
                        while (dx > world_span_x * 0.5f)
                        {
                            dx -= world_span_x;
                        }

                        while (dx < -world_span_x * 0.5f)
                        {
                            dx += world_span_x;
                        }
                    }

                    if (world_span_z > 0.0f)
                    {
                        while (dz > world_span_z * 0.5f)
                        {
                            dz -= world_span_z;
                        }

                        while (dz < -world_span_z * 0.5f)
                        {
                            dz += world_span_z;
                        }
                    }

                    if (seg_len_sq > 0.00001f)
                    {
                        t = vast_clampf((dx * seg_x + dz * seg_z) / seg_len_sq, 0.0f, 1.0f);
                    }

                    perp_dx = dx - seg_x * t;
                    perp_dz = dz - seg_z * t;
                    perp_dist = vast_sqrtf(perp_dx * perp_dx + perp_dz * perp_dz);

                    if (perp_dist >= outer_w)
                    {
                        continue;
                    }

                    inner_w = outer_w * 0.6f;

                    if (perp_dist > inner_w)
                    {
                        f32 denom = outer_w - inner_w;
                        f32 edge_t = (denom > 0.00001f) ? ((perp_dist - inner_w) / denom) : 1.0f;

                        if (edge_t >= 1.0f)
                        {
                            w_slope = 0.0f;
                        }
                        else
                        {
                            w_slope = 0.5f * (1.0f + vast_cosf(edge_t * 3.14159265f));
                        }
                    }

                    if (w_slope > 0.0f)
                    {
                        f32 prev_w = stamp_texture_data[out_base + 1];
                        f32 next_w = prev_w + w_slope;
                        f32 prev_target = stamp_texture_data[out_base + 2];
                        f32 target_h = stamp->start_height + t * (stamp->end_height - stamp->start_height);

                        if (next_w > 0.00001f)
                        {
                            stamp_texture_data[out_base + 2] = (prev_target * prev_w + target_h * w_slope) / next_w;
                        }

                        stamp_texture_data[out_base + 1] = (next_w < 1.0f) ? next_w : 1.0f;
                    }
                }
            }
        }
    }

    return stamp_applied_for_tile;
}

/* #############################################################################
 * # [SECTION] Tile Renderer
 * #############################################################################
 */
VAST_API void vast_tile_shader_heightmap_load(vast_platform_state *platform_state, vast_state *state)
{
    vast_opengl_api *gl = &platform_state->graphics.opengl;

    vast_asset asset_vertex = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_VERT_BASE);
    vast_asset asset_fragment = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_FRAG_HEIGHTMAP);

    if (!asset_vertex.data || !asset_fragment.data)
    {
        return;
    }

    if (opengl_shader_load(platform_state, &state->tiles_hm_shader.header, (s8 *)asset_vertex.data, (s8 *)asset_fragment.data))
    {
        state->tiles_hm_shader.loc_tile_offset = gl->glGetUniformLocation(state->tiles_hm_shader.header.program, "u_tile_offset");
        state->tiles_hm_shader.loc_tile_size = gl->glGetUniformLocation(state->tiles_hm_shader.header.program, "u_tile_size");
        state->tiles_hm_shader.loc_texture_size = gl->glGetUniformLocation(state->tiles_hm_shader.header.program, "u_texture_size");
        state->tiles_hm_shader.loc_stamp_map = gl->glGetUniformLocation(state->tiles_hm_shader.header.program, "u_stamp_map");
        state->tiles_hm_shader.loc_stamp_core_size = gl->glGetUniformLocation(state->tiles_hm_shader.header.program, "u_stamp_core_size");
        state->tiles_hm_shader.loc_stamp_available = gl->glGetUniformLocation(state->tiles_hm_shader.header.program, "u_stamp_available");
    }
    else
    {
        platform_state->api.io_print("Cannot compile tile heightmap shaders!\n");
    }
}

VAST_API void vast_tile_shader_normalmap_load(vast_platform_state *platform_state, vast_state *state)
{
    vast_opengl_api *gl = &platform_state->graphics.opengl;

    vast_asset asset_vertex = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_VERT_BASE);
    vast_asset asset_fragment = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_FRAG_NORMALMAP);

    if (!asset_vertex.data || !asset_fragment.data)
    {
        return;
    }

    if (opengl_shader_load(platform_state, &state->tiles_nm_shader.header, (s8 *)asset_vertex.data, (s8 *)asset_fragment.data))
    {
        state->tiles_nm_shader.loc_tile_offset = gl->glGetUniformLocation(state->tiles_nm_shader.header.program, "u_tile_offset");
        state->tiles_nm_shader.loc_tile_size = gl->glGetUniformLocation(state->tiles_nm_shader.header.program, "u_tile_size");
        state->tiles_nm_shader.loc_texture_size = gl->glGetUniformLocation(state->tiles_nm_shader.header.program, "u_texture_size");
        state->tiles_nm_shader.loc_stamp_map = gl->glGetUniformLocation(state->tiles_nm_shader.header.program, "u_stamp_map");
        state->tiles_nm_shader.loc_stamp_core_size = gl->glGetUniformLocation(state->tiles_nm_shader.header.program, "u_stamp_core_size");
        state->tiles_nm_shader.loc_stamp_available = gl->glGetUniformLocation(state->tiles_nm_shader.header.program, "u_stamp_available");
    }
    else
    {
        platform_state->api.io_print("Cannot compile tile normal map shaders!\n");
    }
}

VAST_API void vast_tile_shader_final_load(vast_platform_state *platform_state, vast_state *state)
{
    vast_opengl_api *gl = &platform_state->graphics.opengl;

    vast_asset asset_vertex = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_VERT_TILE_RENDER);
    vast_asset asset_fragment = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_FRAG_TILE_RENDER);

    if (!asset_vertex.data || !asset_fragment.data)
    {
        return;
    }

    if (opengl_shader_load(platform_state, &state->tiles_shader.header, (s8 *)asset_vertex.data, (s8 *)asset_fragment.data))
    {
        state->tiles_shader.loc_tile_offset = gl->glGetUniformLocation(state->tiles_shader.header.program, "u_tile_offset");
        state->tiles_shader.loc_view_projection = gl->glGetUniformLocation(state->tiles_shader.header.program, "u_vp");
        state->tiles_shader.loc_is_dirty = gl->glGetUniformLocation(state->tiles_shader.header.program, "u_is_dirty");
        state->tiles_shader.loc_heightmap = gl->glGetUniformLocation(state->tiles_shader.header.program, "u_heightmap");
        state->tiles_shader.loc_normalmap = gl->glGetUniformLocation(state->tiles_shader.header.program, "u_normalmap");
        state->tiles_shader.loc_noisemap = gl->glGetUniformLocation(state->tiles_shader.header.program, "u_noisemap");
        state->tiles_shader.loc_texture_array_layer = gl->glGetUniformLocation(state->tiles_shader.header.program, "u_texture_array_layer");
        state->tiles_shader.loc_tile_size = gl->glGetUniformLocation(state->tiles_shader.header.program, "u_tile_size");
        state->tiles_shader.loc_grid_res = gl->glGetUniformLocation(state->tiles_shader.header.program, "u_grid_res");
        state->tiles_shader.loc_visualization_mode = gl->glGetUniformLocation(state->tiles_shader.header.program, "u_visualization_mode");
        state->tiles_shader.loc_iResolution = gl->glGetUniformLocation(state->tiles_shader.header.program, "iResolution");
        state->tiles_shader.loc_iTime = gl->glGetUniformLocation(state->tiles_shader.header.program, "iTime");
        state->tiles_shader.loc_iMouse = gl->glGetUniformLocation(state->tiles_shader.header.program, "iMouse");
        state->tiles_shader.loc_sun_dir = gl->glGetUniformLocation(state->tiles_shader.header.program, "sunDir");
        state->tiles_shader.loc_camera = gl->glGetUniformLocation(state->tiles_shader.header.program, "iCamera");
        state->tiles_shader.loc_camera_view_dir = gl->glGetUniformLocation(state->tiles_shader.header.program, "iViewDir");
    }
    else
    {
        platform_state->api.io_print("Cannot compile tiles shaders!\n");
    }
}

VAST_API void vast_tile_shader_water_load(vast_platform_state *platform_state, vast_state *state)
{
    vast_opengl_api *gl = &platform_state->graphics.opengl;

    vast_asset asset_vertex = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_VERT_WATER);
    vast_asset asset_fragment = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_FRAG_WATER);

    if (!asset_vertex.data || !asset_fragment.data)
    {
        return;
    }

    if (opengl_shader_load(platform_state, &state->water_shader.header, (s8 *)asset_vertex.data, (s8 *)asset_fragment.data))
    {
        state->water_shader.loc_tile_offset = gl->glGetUniformLocation(state->water_shader.header.program, "u_tile_offset");
        state->water_shader.loc_view_projection = gl->glGetUniformLocation(state->water_shader.header.program, "u_vp");
        state->water_shader.loc_heightmap = gl->glGetUniformLocation(state->water_shader.header.program, "u_heightmap");
        state->water_shader.loc_normalmap = gl->glGetUniformLocation(state->water_shader.header.program, "u_normalmap");
        state->water_shader.loc_noisemap = gl->glGetUniformLocation(state->water_shader.header.program, "u_noisemap");
        state->water_shader.loc_texture_array_layer = gl->glGetUniformLocation(state->water_shader.header.program, "u_texture_array_layer");
        state->water_shader.loc_water_level = gl->glGetUniformLocation(state->water_shader.header.program, "u_water_level");
        state->water_shader.loc_tile_size = gl->glGetUniformLocation(state->water_shader.header.program, "u_tile_size");
        state->water_shader.loc_grid_res = gl->glGetUniformLocation(state->water_shader.header.program, "u_grid_res");
        state->water_shader.loc_iTime = gl->glGetUniformLocation(state->water_shader.header.program, "iTime");
        state->water_shader.loc_sun_dir = gl->glGetUniformLocation(state->water_shader.header.program, "sunDir");
        state->water_shader.loc_camera = gl->glGetUniformLocation(state->water_shader.header.program, "iCamera");
        state->water_shader.loc_texture_size = gl->glGetUniformLocation(state->water_shader.header.program, "u_texture_size");
        state->water_shader.loc_lod = gl->glGetUniformLocation(state->water_shader.header.program, "u_lod");
    }
    else
    {
        platform_state->api.io_print("Cannot compile water shaders!\n");
    }
}

/* #############################################################################
 * # [SECTION] Texture Pool Slot Allocations and Ownership Tracking
 * #############################################################################
 */
/* TODO(nickscha): Not bulletproof yet */
VAST_API i32 vast_tile_aquire_texture_array_layer(
    vast_tiles *t, u32 tile_index,
    u8 *texture_layer_used,
    i32 *texture_layer_next_free,
    i32 *lod_texture_pool_size)
{
    u32 i;

    i32 lod_current = t->tile_lod_current[tile_index];
    i32 lod_required = t->tile_lod_required[tile_index];
    i32 texture_layer_current;
    i32 texture_layer_assigned;

    if (!t || !texture_layer_used || !texture_layer_next_free || !lod_texture_pool_size)
    {
        return -1;
    }

    if (lod_required < 0 || lod_required > t->tile_lod_max)
    {
        return -1;
    }

    /* Nothing changes */
    if (lod_current == lod_required && t->texture_layer[tile_index] >= 0)
    {
        return t->texture_layer[tile_index];
    }

    if (lod_current == -1)
    {
        lod_current = lod_required;
    }

    texture_layer_current = t->texture_layer[tile_index];

    /* Current LOD has texture layer assigned. Free istate->tiles. */
    if (texture_layer_current >= 0 && lod_current >= 0)
    {
        texture_layer_used[lod_current * VAST_TILES_TOTAL + texture_layer_current] = 0;
        texture_layer_next_free[lod_current] = texture_layer_current;
    }

    texture_layer_assigned = texture_layer_next_free[lod_required];

    if (texture_layer_assigned < 0 || texture_layer_assigned >= lod_texture_pool_size[lod_required])
    {
        return -1;
    }

    /* Mark as used */
    texture_layer_used[lod_required * VAST_TILES_TOTAL + texture_layer_assigned] = 1;

    /* Find the next free texture layer */
    {
        i32 texture_array_layer_capacity_required = lod_texture_pool_size[lod_required];
        i32 next_free = -1;

        for (i = 0; i < (u32)texture_array_layer_capacity_required; ++i)
        {
            if (!texture_layer_used[lod_required * VAST_TILES_TOTAL + (i32)i])
            {
                next_free = (i32)i;
                break;
            }
        }

        texture_layer_next_free[lod_required] = next_free;
        t->texture_layer[tile_index] = texture_layer_assigned;
    }

    return texture_layer_assigned;
}

VAST_API void vast_export_heightmap_ppm(
    vast_platform_state *platform_state,
    vast_state *state,
    s8 *filename,
    f32 *heightmap_data,
    u32 width,
    u32 height)
{
    u32 pixel_count = width * height;
    u8 *rgb_buf;
    f32 min_h;
    f32 max_h;
    f32 span;
    u32 i;

    if (!heightmap_data || pixel_count == 0)
    {
        return;
    }

    rgb_buf = (u8 *)vast_memory_allocate(&state->memory_region_transient, pixel_count * 3u);

    if (!rgb_buf)
    {
        platform_state->api.io_print("[vast][error] cannot allocate memory rgb_buf!\n");
        return;
    }

    min_h = heightmap_data[0];
    max_h = heightmap_data[0];

    for (i = 1u; i < pixel_count; ++i)
    {
        f32 h = heightmap_data[i];
        if (h < min_h)
        {
            min_h = h;
        }
        if (h > max_h)
        {
            max_h = h;
        }
    }

    span = max_h - min_h;

    for (i = 0u; i < pixel_count; ++i)
    {
        f32 norm = (span > 0.00001f) ? ((heightmap_data[i] - min_h) / span) : 0.0f;
        u8 v;

        if (norm < 0.0f)
        {
            norm = 0.0f;
        }
        if (norm > 1.0f)
        {
            norm = 1.0f;
        }

        v = (u8)(norm * 255.0f + 0.5f);
        rgb_buf[i * 3u + 0u] = v;
        rgb_buf[i * 3u + 1u] = v;
        rgb_buf[i * 3u + 2u] = v;
    }

    vast_ppm_p6_write(platform_state, &state->memory_region_transient, filename, rgb_buf, width, height);
}

/* TODO(nickscha): cleanup */
VAST_API void vast_render_textures(
    vast_platform_state *platform_state,
    vast_state *state)
{
    vast_opengl_api *gl = &platform_state->graphics.opengl;

    static u8 initialized = 0;

    static u32 heightmap_resolution = 1024;
    static u32 normalmap_resolution = 1024;

    static u32 heightmap_texture_id = 0;
    static u32 normalmap_texture_id = 0;

    static u32 heightmap_framebuffer_id = 0;
    static u32 normalmap_framebuffer_id = 0;

    static u32 dummy_vao = 0;

    f32 tile_world_size = 2800.0f;
    i32 camera_tile_x = vast_tile_calculate_camera_tile(&state->tiles, state->camera.position.x);
    i32 camera_tile_z = vast_tile_calculate_camera_tile(&state->tiles, state->camera.position.z);
    u32 tile_index = vast_tile_index(camera_tile_x, camera_tile_z);

    f32 tile_offset_x = (f32)state->tiles.tile_x[tile_index];
    f32 tile_offset_z = (f32)state->tiles.tile_z[tile_index];

    if (!initialized)
    {
        /* Dummy VAO */
        gl->glGenVertexArrays(1, &dummy_vao);

        /* Heightmap texture */
        gl->glGenTextures(1, &heightmap_texture_id);
        gl->glBindTexture(GL_TEXTURE_2D, heightmap_texture_id);
        gl->glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, (i32)heightmap_resolution, (i32)heightmap_resolution, 0, GL_RED, GL_FLOAT, VAST_NULL);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        /* Normalmap texture */
        gl->glGenTextures(1, &normalmap_texture_id);
        gl->glBindTexture(GL_TEXTURE_2D, normalmap_texture_id);
        gl->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, (i32)normalmap_resolution, (i32)normalmap_resolution, 0, GL_RGB, GL_UNSIGNED_BYTE, VAST_NULL);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        /* Heightmap framebuffer */
        gl->glGenFramebuffers(1, &heightmap_framebuffer_id);
        gl->glBindFramebuffer(GL_FRAMEBUFFER, heightmap_framebuffer_id);
        gl->glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, heightmap_texture_id, 0);

        /* Normalmap framebuffer */
        gl->glGenFramebuffers(1, &normalmap_framebuffer_id);
        gl->glBindFramebuffer(GL_FRAMEBUFFER, normalmap_framebuffer_id);
        gl->glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, normalmap_texture_id, 0);

        gl->glBindFramebuffer(GL_FRAMEBUFFER, 0);

        initialized = 1;
    }

    VAST_PROFILER_BEGIN(texture_export);

    gl->glBindVertexArray(dummy_vao);

    /* Heightmap Render */
    gl->glBindFramebuffer(GL_FRAMEBUFFER, heightmap_framebuffer_id);
    gl->glViewport(0, 0, (i32)heightmap_resolution, (i32)heightmap_resolution);
    gl->glUseProgram(state->tiles_hm_shader.header.program);
    gl->glUniform2f(state->tiles_hm_shader.loc_tile_offset, tile_offset_x, tile_offset_z);
    gl->glUniform1f(state->tiles_hm_shader.loc_texture_size, (f32)heightmap_resolution);
    gl->glUniform1f(state->tiles_hm_shader.loc_tile_size, tile_world_size);
    gl->glDrawArrays(GL_TRIANGLES, 0, 3);
    gl->glBindFramebuffer(GL_FRAMEBUFFER, 0);

    /* Normalmap Render */
    gl->glBindFramebuffer(GL_FRAMEBUFFER, normalmap_framebuffer_id);
    gl->glViewport(0, 0, (i32)normalmap_resolution, (i32)normalmap_resolution);
    gl->glUseProgram(state->tiles_nm_shader.header.program);
    gl->glUniform2f(state->tiles_nm_shader.loc_tile_offset, tile_offset_x, tile_offset_z);
    gl->glUniform1f(state->tiles_nm_shader.loc_texture_size, (f32)normalmap_resolution);
    gl->glUniform1f(state->tiles_nm_shader.loc_tile_size, tile_world_size);
    gl->glDrawArrays(GL_TRIANGLES, 0, 3);
    gl->glBindFramebuffer(GL_FRAMEBUFFER, 0);

    {
        u32 heightmap_data_size = heightmap_resolution * heightmap_resolution * sizeof(f32);
        u32 normalmap_data_size = normalmap_resolution * normalmap_resolution * 3u;

        f32 *heightmap_data = (f32 *)vast_memory_allocate(&state->memory_region_transient, heightmap_data_size);
        u8 *normalmap_data = (u8 *)vast_memory_allocate(&state->memory_region_transient, normalmap_data_size);

        if (!heightmap_data)
        {
            platform_state->api.io_print("[vast][error] cannot allocate memory for heightmap_data!\n");
        }

        if (!normalmap_data)
        {
            platform_state->api.io_print("[vast][error] cannot allocate memory for normalmap_data!\n");
        }

        gl->glBindTexture(GL_TEXTURE_2D, heightmap_texture_id);
        gl->glGetTexImage(GL_TEXTURE_2D, 0, GL_RED, GL_FLOAT, heightmap_data);
        gl->glBindTexture(GL_TEXTURE_2D, 0);

        gl->glBindTexture(GL_TEXTURE_2D, normalmap_texture_id);
        gl->glGetTexImage(GL_TEXTURE_2D, 0, GL_RGB, GL_UNSIGNED_BYTE, normalmap_data);
        gl->glBindTexture(GL_TEXTURE_2D, 0);

        vast_export_heightmap_ppm(platform_state, state, "tile_heightmap.ppm", heightmap_data, heightmap_resolution, heightmap_resolution);
        vast_ppm_p6_write(platform_state, &state->memory_region_transient, "tile_normalmap.ppm", normalmap_data, normalmap_resolution, normalmap_resolution);

        /* SVG Export */
        {
            u32 sb_buffer_size = 1024u * 1024u * 4u; /* 4 MB */
            vast_sb sb;
            vast_svg_dimensions svg_dim;

            sb.size = sb_buffer_size;
            sb.length = 0;
            sb.buffer = (s8 *)vast_memory_allocate(&state->memory_region_transient, sb_buffer_size);

            svg_dim = vast_svg_dimensions_a3_landscape;

            vast_svg_header(&sb, svg_dim);
            vast_svg_export_tile_overview_wireframe(
                &sb,
                svg_dim,
                heightmap_data,
                heightmap_resolution,
                heightmap_resolution,
                16u,
                tile_offset_x,
                tile_offset_z,
                tile_world_size);
            vast_svg_footer(&sb);

            platform_state->api.io_file_write("tile.svg", (u8 *)sb.buffer, sb.length);

            sb.length = 0;

            vast_svg_header(&sb, svg_dim);
            vast_svg_export_tile_overview(
                &sb,
                svg_dim,
                heightmap_data,
                normalmap_data,
                normalmap_resolution,
                normalmap_resolution,
                heightmap_resolution,
                heightmap_resolution,
                16u,
                tile_offset_x,
                tile_offset_z,
                tile_world_size);
            vast_svg_footer(&sb);

            platform_state->api.io_file_write("tile_filled.svg", (u8 *)sb.buffer, sb.length);

            sb.length = 0;

            vast_svg_header(&sb, svg_dim);
            vast_svg_export_tile_flow_lines(
                &sb,
                svg_dim,
                heightmap_data,
                heightmap_resolution,
                heightmap_resolution,
                4u,
                16u,
                tile_offset_x,
                tile_offset_z,
                tile_world_size,
                (s8 *)"#00ff88",
                (s8 *)"0.3");
            vast_svg_footer(&sb);

            platform_state->api.io_file_write("tile_flow.svg", (u8 *)sb.buffer, sb.length);

            sb.length = 0;

            vast_svg_header(&sb, svg_dim);
            vast_svg_export_tile_flow_lines_smooth(
                &sb,
                svg_dim,
                heightmap_data,
                heightmap_resolution,
                heightmap_resolution,
                4u,
                16u,
                tile_offset_x,
                tile_offset_z,
                tile_world_size,
                (s8 *)"#00ff88",
                (s8 *)"0.3");
            vast_svg_footer(&sb);

            platform_state->api.io_file_write("tile_flow_smooth.svg", (u8 *)sb.buffer, sb.length);
        }
    }

    VAST_PROFILER_END(texture_export);

    /* Reset Window state */
    gl->glViewport(0, 0, (i32)platform_state->window.width, (i32)platform_state->window.height);
}

/* #############################################################################
 * # [SECTION] Tile Rendering
 * #############################################################################
 */
VAST_API VAST_INLINE f32 vast_tilie_camera_backface_factor(
    vast_tiles *t,
    f32 cam_x,
    f32 cam_z,
    f32 fwd_x,
    f32 fwd_z,
    f32 morph_margin)
{
    vast_vec4 b;
    f32 dist_edge;
    f32 u;

    if (!t || morph_margin <= 0.0f)
    {
        return 1.0f;
    }

    b = vast_tile_calculate_bounds(t, cam_x, cam_z);

    if (vast_absf(fwd_x) >= vast_absf(fwd_z))
    {
        dist_edge = (fwd_x >= 0.0f) ? (cam_x - b.x) : (b.y - cam_x);
    }
    else
    {
        dist_edge = (fwd_z >= 0.0f) ? (cam_z - b.z) : (b.w - cam_z);
    }

    if (dist_edge >= morph_margin)
    {
        return 1.0f;
    }

    if (dist_edge <= 0.0f)
    {
        return 0.0f;
    }

    u = 1.0f - (dist_edge / morph_margin);
    return 1.0f - (u * u * (3.0f - 2.0f * u));
}

VAST_API void vast_tile_render(vast_platform_state *platform_state, vast_state *state)
{
    static u8 tiles_initialized = 0;

    static u32 *grid_vaos;
    static u32 *grid_vbos;
    static u32 *grid_ibos;
    static i32 *gridIndexCounts;
    static u32 *lod_instance_vbos;

    static u32 scratch_vao;
    static u32 scratch_fbo;

    /* Per-LOD Texture Array Handles */
    static u32 *lod_heightmap_arrays;
    static u32 *lod_normalmap_arrays;
    static u8 *texture_layer_used;       /* TODO(nickscha): Reset on tile init !*/
    static i32 *texture_layer_next_free; /* TODO(nickscha): Reset on tile init !*/
    static i32 *lod_texture_pool_size;

    static u32 lod_count = 0;

    static f32 stamp_strength = 50.0f; /* TODO(nickscha): for testing stmap updates */

    vast_opengl_api *gl = &platform_state->graphics.opengl;

    if (!tiles_initialized)
    {
        VAST_PROFILER_BEGIN(tile_init);
        vast_tiles_init(&state->tiles, state->camera.position.x, state->camera.position.z, state->tile_world_size);
        VAST_PROFILER_END(tile_init);

        lod_count = (u32)state->tiles.tile_lod_max + 1;

        /* Allocate permanent tile memory */
        {
            grid_vaos = (u32 *)vast_memory_allocate(&state->memory_region_permanent, lod_count * sizeof(u32));
            grid_vbos = (u32 *)vast_memory_allocate(&state->memory_region_permanent, lod_count * sizeof(u32));
            grid_ibos = (u32 *)vast_memory_allocate(&state->memory_region_permanent, lod_count * sizeof(u32));
            gridIndexCounts = (i32 *)vast_memory_allocate(&state->memory_region_permanent, lod_count * sizeof(i32));
            lod_instance_vbos = (u32 *)vast_memory_allocate(&state->memory_region_permanent, lod_count * sizeof(u32));
            lod_heightmap_arrays = (u32 *)vast_memory_allocate(&state->memory_region_permanent, lod_count * sizeof(u32));
            lod_normalmap_arrays = (u32 *)vast_memory_allocate(&state->memory_region_permanent, lod_count * sizeof(u32));
            texture_layer_used = (u8 *)vast_memory_allocate(&state->memory_region_permanent, lod_count * VAST_TILES_TOTAL * sizeof(u8));
            texture_layer_next_free = (i32 *)vast_memory_allocate(&state->memory_region_permanent, lod_count * sizeof(i32));
            lod_texture_pool_size = (i32 *)vast_memory_allocate(&state->memory_region_permanent, lod_count * sizeof(i32));
        }

        /* Calculate texture pool size */
        {
            u32 lod;

            state->memory_vram_usage = 0;

            for (lod = 0; lod < lod_count; ++lod)
            {
                u32 texture_pool_size = vast_tile_calc_pool_size(&state->tiles, lod);

                s8 tmp[256];
                vast_sb sb = {0};
                sb.size = sizeof(tmp);
                sb.buffer = tmp;

                lod_texture_pool_size[lod] = (i32)texture_pool_size;

                /* Calculate VRAM for height and normalmap textures */
                {
                    i32 resolution_heightmap = state->resolution_base_heightmap / (1 << lod) + 1; /* +1 because of skirts */
                    i32 resolution_normalmap = state->resolution_base_normalmap / (1 << lod);
                    u32 lod_vram_usage = ((u32)(resolution_heightmap * resolution_heightmap * 4) * texture_pool_size) +
                                         ((u32)(resolution_normalmap * resolution_normalmap * 3) * texture_pool_size);

                    state->memory_vram_usage += lod_vram_usage;

                    vast_sb_s8(&sb, "lod: ");
                    vast_sb_i32(&sb, (i32)lod);
                    vast_sb_s8(&sb, ", heightmap_res: ");
                    vast_sb_i32_pad(&sb, (i32)resolution_heightmap, 5, ' ', VAST_SB_PAD_LEFT);
                    vast_sb_s8(&sb, ", normalmap_res: ");
                    vast_sb_i32_pad(&sb, (i32)resolution_normalmap, 5, ' ', VAST_SB_PAD_LEFT);
                    vast_sb_s8(&sb, ", texture_pool_size: ");
                    vast_sb_i32_pad(&sb, (i32)texture_pool_size, 5, ' ', VAST_SB_PAD_LEFT);
                    vast_sb_s8(&sb, ", vram: ");
                    vast_sb_f64_pad(&sb, (f64)(lod_vram_usage / 1024.0 / 1024.0), 4, 8, ' ', VAST_SB_PAD_LEFT);
                    vast_sb_s8(&sb, " MB\n");

                    platform_state->api.io_print(sb.buffer);
                }
            }
        }

        /* Setup tiles texture pools */
        {
            u32 lod;

            for (lod = 0; lod < lod_count; ++lod)
            {
                i32 resolution_heightmap = state->resolution_base_heightmap / (1 << lod) + 1; /* +1 because of skirts */
                i32 resolution_normalmap = state->resolution_base_normalmap / (1 << lod);
                i32 texture_pool_size = lod_texture_pool_size[lod];

                /* Heightmap Texture Array (GL_R32F / 4 byte) */
                gl->glGenTextures(1, &lod_heightmap_arrays[lod]);
                gl->glBindTexture(GL_TEXTURE_2D_ARRAY, lod_heightmap_arrays[lod]);
                gl->glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_R32F, resolution_heightmap, resolution_heightmap, texture_pool_size, 0, GL_RED, GL_FLOAT, VAST_NULL);
                gl->glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
                gl->glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                gl->glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                gl->glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

                /* Normalmap Texture Array (GL_RGB8 / 3 byte) */
                gl->glGenTextures(1, &lod_normalmap_arrays[lod]);
                gl->glBindTexture(GL_TEXTURE_2D_ARRAY, lod_normalmap_arrays[lod]);
                gl->glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_RGB8, resolution_normalmap, resolution_normalmap, texture_pool_size, 0, GL_RGB, GL_UNSIGNED_BYTE, VAST_NULL);
                gl->glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                gl->glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                gl->glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                gl->glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            }
        }

        /* Setup tiles shaders */
        vast_tile_shader_heightmap_load(platform_state, state);
        vast_tile_shader_normalmap_load(platform_state, state);
        vast_tile_shader_final_load(platform_state, state);
        vast_tile_shader_water_load(platform_state, state);

        /* Dummy vertex and framebuffer object */
        gl->glGenVertexArrays(1, &scratch_vao);
        gl->glGenFramebuffers(1, &scratch_fbo);

        /* Generate Grid with Skirts for all LOD */
        {
            u32 lod;

            /* Allocate enough memory for vertices and indices */
            u32 vertices_count = ((u32)state->resolution_base_heightmap + 1) * ((u32)state->resolution_base_heightmap + 1) + 600;
            u32 indices_count = ((u32)state->resolution_base_heightmap + 1) * ((u32)state->resolution_base_heightmap + 1) * 6 + 2400;

            vast_geometry_vertex_skirt *vertices = (vast_geometry_vertex_skirt *)vast_memory_allocate(&state->memory_region_transient, sizeof(vast_geometry_vertex_skirt) * vertices_count);
            u16 *indices = (u16 *)vast_memory_allocate(&state->memory_region_transient, sizeof(u16) * indices_count);

            for (lod = 0; lod < lod_count; ++lod)
            {
                i32 grid_res = (state->resolution_base_heightmap / (1 << lod)) + 1;

                gridIndexCounts[lod] = vast_geometry_grid_skirt(grid_res, vertices, indices);

                gl->glGenVertexArrays(1, &grid_vaos[lod]);
                gl->glBindVertexArray(grid_vaos[lod]);

                /* 1. Vertex Buffer */
                gl->glGenBuffers(1, &grid_vbos[lod]);
                gl->glBindBuffer(GL_ARRAY_BUFFER, grid_vbos[lod]);
                gl->glBufferData(GL_ARRAY_BUFFER, (i32)sizeof(vast_geometry_vertex_skirt) * (i32)vertices_count, vertices, GL_STATIC_DRAW);

                /* 2. Index Buffer */
                gl->glGenBuffers(1, &grid_ibos[lod]);
                gl->glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, grid_ibos[lod]);
                gl->glBufferData(GL_ELEMENT_ARRAY_BUFFER, gridIndexCounts[lod] * (i32)sizeof(u16), indices, GL_STATIC_DRAW);

                /* Attribute 0: UV (vec2) - Per-vertex */
                gl->glEnableVertexAttribArray(0);
                gl->glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(vast_geometry_vertex_skirt), VAST_NULL);

                /* Attribute 1: Is Skirt Flag (float) - Per-vertex */
                gl->glEnableVertexAttribArray(1);
                gl->glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(vast_geometry_vertex_skirt), (void *)(sizeof(f32) * 2));

                /* 3. Instance VBO */
                gl->glGenBuffers(1, &lod_instance_vbos[lod]);
                gl->glBindBuffer(GL_ARRAY_BUFFER, lod_instance_vbos[lod]);
                gl->glBufferData(GL_ARRAY_BUFFER, (i32)sizeof(vast_tile_instance_data) * VAST_TILES_TOTAL, VAST_NULL, GL_DYNAMIC_DRAW);

                /* Attribute 2: Instance Offset (vec2) - Per-instance */
                gl->glEnableVertexAttribArray(2);
                gl->glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(vast_tile_instance_data), VAST_NULL);
                gl->glVertexAttribDivisor(2, 1);

                /* Attribute 3: Instance Data (vec2: texture_layer, is_dirty, transition_factor) - Per-instance */
                gl->glEnableVertexAttribArray(3);
                gl->glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(vast_tile_instance_data), (void *)(sizeof(f32) * 2));
                gl->glVertexAttribDivisor(3, 1);

                gl->glBindVertexArray(0);
            }
        }

        tiles_initialized = 1;
    }

/* Hot reload */
#ifndef VAST_RELEASE
    {
        static f64 hot_reload_accum = 0.0;

        hot_reload_accum += platform_state->timing.time_delta;

        if (hot_reload_accum >= 2.0)
        {
            hot_reload_accum = 0.0;

            VAST_PROFILER_BEGIN(tile_shader_hot_reload);
            {
                vast_asset asset_height = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_FRAG_HEIGHTMAP);
                vast_asset asset_normal = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_FRAG_NORMALMAP);
                vast_asset asset_tile = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_FRAG_TILE_RENDER);

                if (asset_height.changed)
                {
                    vast_tile_shader_heightmap_load(platform_state, state);
                }

                if (asset_normal.changed)
                {
                    vast_tile_shader_normalmap_load(platform_state, state);
                }

                if (asset_tile.changed)
                {
                    vast_tile_shader_final_load(platform_state, state);
                }

                /* Regenerate terrain fully */
                if (asset_height.changed || asset_normal.changed)
                {
                    vast_tiles_init(&state->tiles, state->camera.position.x, state->camera.position.z, state->tile_world_size);
                }
            }
            VAST_PROFILER_END(tile_shader_hot_reload);
        }
    }
#endif

    /* Test camera movement tile change */
    if (platform_state->input.keyboard.keys_is_down[VAST_KEYBOARD_KEY_I] && !platform_state->input.keyboard.keys_was_down[VAST_KEYBOARD_KEY_I])
    {
        static u8 camera_sim_enabled = 0;

        if (!camera_sim_enabled)
        {
            state->camera.position = vast_vec3_init(-128.0f, 146.0f, 51.0f);
            state->camera.forward = vast_vec3_init(1.0f, 0.0f, 0.0f);
            state->camera.right = vast_vec3_init(0.0f, 0.0f, 1.0f);
            state->camera.yaw = 2.8f;
            state->camera.fov = 29.0f;
            camera_sim_enabled = 1;
        }
        else
        {
            state->camera.position.x = state->camera.position.x < -128.0f ? -128.0f : -129.0f;
        }
    }

    /* Check for new dirty tiles */
    VAST_PROFILER_BEGIN(tile_update);
    vast_tiles_update(&state->tiles, &state->view_frustum, state->camera.position.x, state->camera.position.z);
    VAST_PROFILER_END(tile_update);

    /* Simple prototype to dynamically change terrain */
    {
        f32 stamp_strength_old = stamp_strength;

        if (platform_state->input.keyboard.keys_is_down[VAST_KEYBOARD_KEY_8] && platform_state->input.keyboard.keys_was_down[VAST_KEYBOARD_KEY_8])
        {
            stamp_strength -= 10.0f;
        }

        if (platform_state->input.keyboard.keys_is_down[VAST_KEYBOARD_KEY_9] && platform_state->input.keyboard.keys_was_down[VAST_KEYBOARD_KEY_9])
        {
            stamp_strength += 10.0f;
        }

        if (stamp_strength_old != stamp_strength)
        {
            i32 camera_tile_x = vast_tile_calculate_camera_tile(&state->tiles, state->camera.position.x);
            i32 camera_tile_z = vast_tile_calculate_camera_tile(&state->tiles, state->camera.position.z);

            vast_tile_mark_dirty(&state->tiles, vast_tile_index(camera_tile_x, camera_tile_z));
            vast_tile_mark_dirty(&state->tiles, vast_tile_index(camera_tile_x + 1, camera_tile_z));
            vast_tile_mark_dirty(&state->tiles, vast_tile_index(camera_tile_x - 1, camera_tile_z));
            vast_tile_mark_dirty(&state->tiles, vast_tile_index(camera_tile_x, camera_tile_z + 1));
            vast_tile_mark_dirty(&state->tiles, vast_tile_index(camera_tile_x, camera_tile_z - 1));
            vast_tiles_sort_dirty_by_distance_and_visibility(&state->tiles);
        }
    }

    /* Process dirty tiles */
    if (state->tiles.dirty_indices_count > 0)
    {
#define STAMP_GUTTER 2
        static u32 stamp_texture_id = 0;
        static u8 stamp_tex_initialized = 0;

        i32 stamp_core_size = state->resolution_base_stampmap;
        i32 stamp_texture_size = stamp_core_size + STAMP_GUTTER * 2;

        static u32 stamp_buf_bytes = 0;
        static f32 *stamp_buf = VAST_NULL;

        /* When no tiles calculated process everything in one frame otherwise introduce frame pacing */
        i32 updates_per_frame = state->tiles.dirty_indices_count == VAST_TILES_TOTAL ? VAST_TILES_TOTAL : 6;

        if (!stamp_tex_initialized)
        {
            gl->glGenTextures(1, &stamp_texture_id);
            gl->glBindTexture(GL_TEXTURE_2D, stamp_texture_id);
            gl->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB32F, stamp_texture_size, stamp_texture_size, 0, GL_RGB, GL_FLOAT, VAST_NULL);
            gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

            state->memory_vram_usage += (u32)(stamp_texture_size * stamp_texture_size * 12);

            stamp_buf_bytes = (u32)(stamp_texture_size * stamp_texture_size * 3 * (i32)sizeof(f32));
            stamp_buf = (f32 *)vast_memory_allocate(&state->memory_region_permanent, stamp_buf_bytes);

            stamp_tex_initialized = 1;
        }

        {
            vast_stamp stamp_delta = {0};
            vast_stamp stamp_flatten = {0};
            vast_stamp stamp_slope = {0};

            stamp_delta.type = VAST_STAMP_TYPE_RAISE_DIG;
            stamp_delta.world_center_x = 80.0f;
            stamp_delta.world_center_z = 0.0f;
            stamp_delta.radius = 100.0f;
            stamp_delta.value = stamp_strength;

            stamp_flatten.type = VAST_STAMP_TYPE_FLATTEN;
            stamp_flatten.world_center_x = 240.0f;
            stamp_flatten.world_center_z = 0.0f;
            stamp_flatten.radius = 80.0f;
            stamp_flatten.value = stamp_strength; /* Target height */

            stamp_slope.type = VAST_STAMP_TYPE_SLOPE;
            stamp_slope.start_x = -100.0f;
            stamp_slope.start_z = 0.0f;
            stamp_slope.start_height = 5.0f;
            stamp_slope.end_x = -100.0f;
            stamp_slope.end_z = -100.0f;
            stamp_slope.end_height = stamp_strength;
            stamp_slope.half_width = 18.0f;
            stamp_slope.core_ratio = 0.6f;

            vast_stamps[0] = stamp_delta;
            vast_stamps[1] = stamp_flatten;
            vast_stamps[2] = stamp_slope;
            vast_stamps_count = 3;
        }

        VAST_PROFILER_BEGIN(tile_process_dirty);

        while (updates_per_frame > 0 && state->tiles.dirty_indices_count > 0)
        {
            u32 last_tile_index = state->tiles.dirty_indices_count - 1;
            u32 tile_index = state->tiles.dirty_indices[last_tile_index];

            i8 tile_lod_required = state->tiles.tile_lod_required[tile_index];

            i32 height_tex_size = state->resolution_base_heightmap / (1 << tile_lod_required) + 1; /* +1 because of skirts */
            i32 normal_tex_size = state->resolution_base_normalmap / (1 << tile_lod_required);

            i32 texture_array_layer = vast_tile_aquire_texture_array_layer(&state->tiles, tile_index, texture_layer_used, texture_layer_next_free, lod_texture_pool_size);

            u8 tile_has_stamp = 0;

            if (texture_array_layer == -1)
            {
                s8 tmp[128];
                vast_sb sb = {0};
                sb.size = sizeof(tmp);
                sb.buffer = tmp;

                vast_sb_s8(&sb, "tile_index: ");
                vast_sb_i32(&sb, (i32)tile_index);
                vast_sb_s8(&sb, "\n");

                vast_sb_s8(&sb, "tile_lod_required: ");
                vast_sb_i32(&sb, (i32)tile_lod_required);
                vast_sb_s8(&sb, "\n");

                platform_state->api.io_print("[ERROR] no next free texutre_array_layer left!\n");
                platform_state->api.io_print(sb.buffer);
            }

            gl->glBindVertexArray(scratch_vao);
            gl->glBindFramebuffer(GL_FRAMEBUFFER, scratch_fbo);

            VAST_PROFILER_BEGIN(tile_generate_stamps);
            {
                tile_has_stamp = vast_stamp_fill_for_tile(
                    platform_state,
                    state,
                    tile_index,
                    (u32)stamp_core_size,
                    (u32)STAMP_GUTTER,
                    stamp_buf);

                if (tile_has_stamp)
                {
                    gl->glActiveTexture(GL_TEXTURE2);
                    gl->glBindTexture(GL_TEXTURE_2D, stamp_texture_id);
                    gl->glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, stamp_texture_size, stamp_texture_size, GL_RGB, GL_FLOAT, stamp_buf);
                }
            }
            VAST_PROFILER_END(tile_generate_stamps);

            /* Render Height Map to Framebuffer */
            VAST_PROFILER_BEGIN(tile_render_heightmap);
            {
                gl->glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, lod_heightmap_arrays[(u32)tile_lod_required], 0, texture_array_layer);
                gl->glViewport(0, 0, height_tex_size, height_tex_size);

                gl->glUseProgram(state->tiles_hm_shader.header.program);
                gl->glUniform2f(state->tiles_hm_shader.loc_tile_offset, (f32)state->tiles.tile_x[tile_index], (f32)state->tiles.tile_z[tile_index]);
                gl->glUniform1f(state->tiles_hm_shader.loc_texture_size, (f32)height_tex_size);
                gl->glUniform1f(state->tiles_hm_shader.loc_tile_size, state->tiles.world_size);
                gl->glUniform1i(state->tiles_hm_shader.loc_stamp_map, 2);
                gl->glUniform1f(state->tiles_hm_shader.loc_stamp_core_size, (f32)stamp_core_size);
                gl->glUniform1i(state->tiles_hm_shader.loc_stamp_available, tile_has_stamp);

                gl->glDrawArrays(GL_TRIANGLES, 0, 3);
            }
            VAST_PROFILER_END(tile_render_heightmap);

            /* Render Normal Map to Framebuffer */
            VAST_PROFILER_BEGIN(tile_render_normalmap);
            {
                gl->glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, lod_normalmap_arrays[(u32)tile_lod_required], 0, texture_array_layer);
                gl->glViewport(0, 0, normal_tex_size, normal_tex_size);

                gl->glUseProgram(state->tiles_nm_shader.header.program);
                gl->glUniform2f(state->tiles_nm_shader.loc_tile_offset, (f32)state->tiles.tile_x[tile_index], (f32)state->tiles.tile_z[tile_index]);
                gl->glUniform1f(state->tiles_nm_shader.loc_texture_size, (f32)normal_tex_size);
                gl->glUniform1f(state->tiles_nm_shader.loc_tile_size, state->tiles.world_size);
                gl->glUniform1i(state->tiles_nm_shader.loc_stamp_map, 2);
                gl->glUniform1f(state->tiles_nm_shader.loc_stamp_core_size, (f32)stamp_core_size);
                gl->glUniform1i(state->tiles_nm_shader.loc_stamp_available, tile_has_stamp);

                gl->glDrawArrays(GL_TRIANGLES, 0, 3);
            }
            VAST_PROFILER_END(tile_render_normalmap);

            /* Restore Viewport state */
            gl->glViewport(0, 0, (i32)platform_state->window.width, (i32)platform_state->window.height);
            gl->glBindFramebuffer(GL_FRAMEBUFFER, 0);

            /* CASE 1 coarse to fine */
            if (tile_lod_required < state->tiles.tile_lod_current[tile_index])
            {
                state->tiles.tile_lod_transition_factor[tile_index] = 0.0f;
            }
            else
            {
                state->tiles.tile_lod_transition_factor[tile_index] = 1.0f;
            }

            state->tiles.tile_lod_current[tile_index] = tile_lod_required;
            state->tiles.dirty_indices_count--;
            updates_per_frame--;
        }

        VAST_PROFILER_END(tile_process_dirty);
    }

    /* Render Textures to Files */
    if (platform_state->input.keyboard.keys_is_down[VAST_KEYBOARD_KEY_X] && !platform_state->input.keyboard.keys_was_down[VAST_KEYBOARD_KEY_X])
    {
        vast_render_textures(platform_state, state);
    }

    /* Render Tiles */
    VAST_PROFILER_BEGIN(tile_render);

    /* Calculate how much back of camera is in its tiles 25% border threshold */
    state->camera_tile_backface_factor = vast_tilie_camera_backface_factor(
        &state->tiles,
        state->camera.position.x,
        state->camera.position.z,
        state->camera.forward.x,
        state->camera.forward.z,
        state->tiles.world_size * 0.25f);

    {
        static u8 wireframe_enabled = 0;
        static vast_tile_instance_data instance_buffer[VAST_TILES_TOTAL];

        u32 lod;

        if (platform_state->input.keyboard.keys_is_down[VAST_KEYBOARD_KEY_TAB] && !platform_state->input.keyboard.keys_was_down[VAST_KEYBOARD_KEY_TAB])
        {
            wireframe_enabled = !wireframe_enabled;
        }

        if (platform_state->input.keyboard.keys_is_down[VAST_KEYBOARD_KEY_V] && !platform_state->input.keyboard.keys_was_down[VAST_KEYBOARD_KEY_V])
        {
            state->tile_visualization_mode++;

            if (state->tile_visualization_mode > 4)
            {
                state->tile_visualization_mode = 0;
            }
        }

        if (state->rendering_enabled_post)
        {
            gl->glBindFramebuffer(GL_FRAMEBUFFER, state->post_framebuffer_object_id);
        }

        gl->glEnable(GL_CULL_FACE);
        gl->glCullFace(GL_BACK);

        gl->glEnable(GL_DEPTH_TEST);
        gl->glDepthMask(GL_TRUE);
        gl->glDepthFunc(GL_LESS);

        gl->glUseProgram(state->tiles_shader.header.program);
        gl->glUniformMatrix4fv(state->tiles_shader.loc_view_projection, 1, GL_FALSE, state->view_projection.e);
        gl->glUniform3f(state->tiles_shader.loc_iResolution, (f32)platform_state->window.width, (f32)platform_state->window.height, 1.0f);
        gl->glUniform1f(state->tiles_shader.loc_iTime, (f32)platform_state->timing.time_elapsed);
        gl->glUniform3f(state->tiles_shader.loc_iMouse, (f32)platform_state->input.mouse.x, (f32)platform_state->input.mouse.y, 0.0f);
        gl->glUniform3f(state->tiles_shader.loc_camera, state->camera.position.x, state->camera.position.y, state->camera.position.z);
        gl->glUniform3f(state->tiles_shader.loc_camera_view_dir, state->camera.forward.x, state->camera.forward.y, state->camera.forward.z);
        gl->glUniform3f(state->tiles_shader.loc_sun_dir, state->sun_direction.x, state->sun_direction.y, state->sun_direction.z);
        gl->glUniform1i(state->tiles_shader.loc_visualization_mode, (i32)state->tile_visualization_mode);

        gl->glUniform1f(state->tiles_shader.loc_tile_size, state->tiles.world_size);
        gl->glUniform1i(state->tiles_shader.loc_heightmap, 0);
        gl->glUniform1i(state->tiles_shader.loc_normalmap, 1);
        gl->glUniform1i(state->tiles_shader.loc_noisemap, 2);

        gl->glPolygonMode(GL_FRONT_AND_BACK, wireframe_enabled ? GL_LINE : GL_FILL);

        for (lod = 0; lod < lod_count; ++lod)
        {

            i32 instance_count = 0;
            u32 tile_index;
            i32 grid_res = (state->resolution_base_heightmap / (1 << lod)) + 1;

            for (tile_index = 0; tile_index < VAST_TILES_TOTAL; ++tile_index)
            {
                i32 tile_lod_current = state->tiles.tile_lod_current[tile_index];
                i32 texture_array_layer = state->tiles.texture_layer[tile_index];

                u8 tile_is_dirty;

                if (tile_lod_current != (i32)lod || texture_array_layer < 0)
                {
                    continue;
                }

                if (!state->tiles.tile_visible[tile_index])
                {
                    /* Stop LOD geomorphing since the tile is not visible */
                    state->tiles.tile_lod_transition_factor[tile_index] = 1.0f;
                    continue;
                }

                /* Check if tile is dirty */
                tile_is_dirty = vast_tile_is_dirty(&state->tiles, tile_index);

                /* TODO(nickscha) LOD Geomorphing */
                if (!tile_is_dirty)
                {
                    /*
                    Two cases for lod morphing.

                    CASE 1 (LOD Coarse to Fine):
                      The camera moves forward and after crossing the current cameras tile edge
                      the next tile which was coarse becomes fine (e.g. LOD 1 to LOD 0).

                      When the tile switches to fine the transition factor should be 0.0f (coarser morph)
                      and the more the camera moves forward transition to 1.0f (fine).

                    CASE 2 (LOD Fine to Coarse):
                      The camera moves backwards and after crossing the current cameras tile edge
                      the tile which was fine becomes coarse (e.g. LOD 0 to LOD 1).

                      Before the camera switches the tile the transition factor should be 1.0f and
                      just when the camera is on the edge become 0.0f

                    */

                    /* CASE 1 (LOD Coarse to Fine) - Time animation set by trigger */
                    if (state->tiles.tile_lod_transition_factor[tile_index] < 1.0f && vast_tile_is_on_lod_outer_edge(&state->tiles, tile_index))
                    {
                        state->tiles.tile_lod_transition_factor[tile_index] += (f32)platform_state->timing.time_delta * 8.0f;
                        state->tiles.tile_lod_transition_factor[tile_index] = vast_clampf(state->tiles.tile_lod_transition_factor[tile_index], 0.0f, 1.0f);
                    }
                }

                instance_buffer[instance_count].offset_x = (f32)state->tiles.tile_x[tile_index];
                instance_buffer[instance_count].offset_z = (f32)state->tiles.tile_z[tile_index];
                instance_buffer[instance_count].texture_array_layer = (f32)texture_array_layer;
                instance_buffer[instance_count].is_dirty = (f32)tile_is_dirty;
                instance_buffer[instance_count].transition_factor = state->tiles.tile_lod_transition_factor[tile_index];
                instance_count++;
            }

            if (instance_count == 0)
            {
                continue;
            }

            if (!state->rendering_enabled_terrain)
            {
                continue;
            }

            gl->glUniform1f(state->tiles_shader.loc_grid_res, (f32)grid_res);

            gl->glActiveTexture(GL_TEXTURE0);
            gl->glBindTexture(GL_TEXTURE_2D_ARRAY, lod_heightmap_arrays[lod]);

            gl->glActiveTexture(GL_TEXTURE1);
            gl->glBindTexture(GL_TEXTURE_2D_ARRAY, lod_normalmap_arrays[lod]);

            gl->glActiveTexture(GL_TEXTURE2);
            gl->glBindTexture(GL_TEXTURE_2D, state->texture_id_noisemap);

            gl->glBindBuffer(GL_ARRAY_BUFFER, lod_instance_vbos[lod]);
            gl->glBufferSubData(GL_ARRAY_BUFFER, 0, instance_count * (i32)sizeof(vast_tile_instance_data), instance_buffer);

            gl->glBindVertexArray(grid_vaos[lod]);
            gl->glDrawElementsInstanced(GL_TRIANGLES, gridIndexCounts[lod], GL_UNSIGNED_SHORT, VAST_NULL, instance_count);

            state->rendering_draw_calls_terrain++;
        }

        gl->glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        gl->glDisable(GL_CULL_FACE);

        /* Render Water Pass */
        VAST_PROFILER_BEGIN(water_render);
        {
            gl->glUseProgram(state->water_shader.header.program);
            gl->glUniformMatrix4fv(state->water_shader.loc_view_projection, 1, GL_FALSE, state->view_projection.e);
            gl->glUniform1f(state->water_shader.loc_water_level, state->global_water_level);
            gl->glUniform1f(state->water_shader.loc_tile_size, state->tiles.world_size);
            gl->glUniform1f(state->water_shader.loc_iTime, (f32)platform_state->timing.time_elapsed);
            gl->glUniform3f(state->water_shader.loc_sun_dir, state->sun_direction.x, state->sun_direction.y, state->sun_direction.z);
            gl->glUniform3f(state->water_shader.loc_camera, state->camera.position.x, state->camera.position.y, state->camera.position.z);
            gl->glUniform1i(state->water_shader.loc_heightmap, 0);
            gl->glUniform1i(state->water_shader.loc_noisemap, 1);

            /* Enable alpha blending for transparent water */
            gl->glEnable(GL_BLEND);
            gl->glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            /* Keep depth testing enabled so terrain occludes water correctly,
               but disable depth writing so overlapping water waves blend smoothly */
            gl->glDepthMask(GL_FALSE);

            for (lod = 0; lod < lod_count; ++lod)
            {
                i32 instance_count = 0;
                u32 tile_index;
                i32 grid_res = (state->resolution_base_heightmap / (1 << lod)) + 1;
                i32 height_tex_size = (state->resolution_base_heightmap / (1 << (u32)lod)) + 1; /* Match your terrain height size calculation */

                gl->glUniform1f(state->water_shader.loc_grid_res, (f32)grid_res);
                gl->glUniform1f(state->water_shader.loc_texture_size, (f32)height_tex_size);

                for (tile_index = 0; tile_index < VAST_TILES_TOTAL; ++tile_index)
                {
                    i32 tile_lod_current = state->tiles.tile_lod_current[tile_index];
                    i32 texture_array_layer = state->tiles.texture_layer[tile_index];

                    if (tile_lod_current != (i32)lod || texture_array_layer < 0)
                    {
                        continue;
                    }

                    if (!state->tiles.tile_visible[tile_index])
                    {
                        continue;
                    }

                    instance_buffer[instance_count].offset_x = (f32)state->tiles.tile_x[tile_index];
                    instance_buffer[instance_count].offset_z = (f32)state->tiles.tile_z[tile_index];
                    instance_buffer[instance_count].texture_array_layer = (f32)texture_array_layer;
                    instance_count++;
                }

                if (instance_count == 0)
                {
                    continue;
                }

                if (!state->rendering_enabled_water)
                {
                    continue;
                }

                gl->glUniform1f(state->water_shader.loc_grid_res, (f32)grid_res);
                gl->glUniform1i(state->water_shader.loc_lod, (i32)lod);

                gl->glActiveTexture(GL_TEXTURE0);
                gl->glBindTexture(GL_TEXTURE_2D_ARRAY, lod_heightmap_arrays[lod]);

                gl->glActiveTexture(GL_TEXTURE1);
                gl->glBindTexture(GL_TEXTURE_2D, state->texture_id_noisemap);

                gl->glBindBuffer(GL_ARRAY_BUFFER, lod_instance_vbos[lod]);
                gl->glBufferSubData(GL_ARRAY_BUFFER, 0, instance_count * (i32)sizeof(vast_tile_instance_data), instance_buffer);

                gl->glBindVertexArray(grid_vaos[lod]);
                gl->glDrawElementsInstanced(GL_TRIANGLES, gridIndexCounts[lod], GL_UNSIGNED_SHORT, VAST_NULL, instance_count);

                state->rendering_draw_calls_water++;
            }

            /* Restore OpenGL state */
            gl->glDepthMask(GL_TRUE);
            gl->glDisable(GL_BLEND);
        }
        VAST_PROFILER_END(water_render);

        if (state->rendering_enabled_post)
        {
            gl->glBindFramebuffer(GL_FRAMEBUFFER, 0);
        }
    }
    VAST_PROFILER_END(tile_render);
}

#endif /* VAST_TILE_RENDERER_H */