#ifndef VAST_SVG_H
#define VAST_SVG_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h"               /* Basic types (u8, u32, ...)    */
#include "vast.h"                     /* Platform memory struct        */
#include "vast_math_basic.h"          /* Basic math helpers            */
#include "vast_math_linear_algebra.h" /* Matrix / Vector projection    */
#include "vast_string_builder.h"      /* String printing               */

/* #############################################################################
 * # [SECTION] Structs and Data
 * #############################################################################
 */
typedef struct vast_svg_dimensions
{
    u32 width;
    u32 height;

} vast_svg_dimensions;

typedef struct vast_svg_bounds
{
    f32 min_x;
    f32 max_x;
    f32 min_y;
    f32 max_y;
    f32 scale;
    f32 offset_x;
    f32 offset_y;
    u8 valid;

} vast_svg_bounds;

static vast_svg_dimensions vast_svg_dimensions_a3_landscape = {420, 297};

/* #############################################################################
 * # [SECTION] Helper Functions
 * #############################################################################
 */
VAST_API VAST_INLINE f32 vast_svg_cross2d(vast_vec2 a, vast_vec2 b, vast_vec2 c)
{
    return vast_vec2_cross(vast_vec2_sub(b, a), vast_vec2_sub(c, a));
}

VAST_API u8 vast_svg_project_raw(
    vast_mat4x4 vp,
    f32 wx,
    f32 wy,
    f32 wz,
    vast_vec2 *out)
{
    vast_vec3 ndc;

    if (!out)
    {
        return 0u;
    }

    *out = vast_vec2_init(0.0f, 0.0f);

    if (!vast_mat4x4_project_to_ndc(vp, vast_vec3_init(wx, wy, wz), 0.0001f, &ndc))
    {
        return 0u;
    }

    /* Flip Y for SVG screen coordinates (top-down) */
    *out = vast_vec2_init(ndc.x, -ndc.y);

    return 1u;
}

VAST_API vast_vec2 vast_svg_apply_bounds(
    vast_vec2 raw,
    vast_svg_bounds *b)
{
    return vast_vec2_init(raw.x * b->scale + b->offset_x, raw.y * b->scale + b->offset_y);
}

VAST_API vast_svg_bounds vast_svg_compute_bounds(
    vast_mat4x4 vp,
    vast_svg_dimensions dim,
    f32 *heightmap_data,
    u32 grid_width,
    u32 grid_height,
    u32 step,
    f32 origin_x,
    f32 origin_z,
    f32 cell_x,
    f32 cell_z,
    f32 margin)
{
    vast_svg_bounds b;
    u32 gz;
    u32 gx;
    f32 span_x;
    f32 span_y;
    f32 avail_w;
    f32 avail_h;

    b.min_x = 0.0f;
    b.max_x = 0.0f;
    b.min_y = 0.0f;
    b.max_y = 0.0f;
    b.scale = 1.0f;
    b.offset_x = 0.0f;
    b.offset_y = 0.0f;
    b.valid = 0u;

    for (gz = 0u; gz < grid_height; gz += step)
    {
        for (gx = 0u; gx < grid_width; gx += step)
        {
            u32 idx = gz * grid_width + gx;
            f32 wx = origin_x + (f32)gx * cell_x;
            f32 wz = origin_z + (f32)gz * cell_z;
            vast_vec2 p;

            if (!vast_svg_project_raw(vp, wx, heightmap_data[idx], wz, &p))
            {
                continue;
            }

            if (!b.valid)
            {
                b.min_x = b.max_x = p.x;
                b.min_y = b.max_y = p.y;
                b.valid = 1u;
            }
            else
            {
                b.min_x = vast_minf(b.min_x, p.x);
                b.max_x = vast_maxf(b.max_x, p.x);
                b.min_y = vast_minf(b.min_y, p.y);
                b.max_y = vast_maxf(b.max_y, p.y);
            }
        }
    }

    if (!b.valid)
    {
        return b;
    }

    span_x = vast_maxf(b.max_x - b.min_x, 0.0001f);
    span_y = vast_maxf(b.max_y - b.min_y, 0.0001f);

    avail_w = vast_maxf((f32)dim.width - margin * 2.0f, 1.0f);
    avail_h = vast_maxf((f32)dim.height - margin * 2.0f, 1.0f);

    b.scale = vast_minf(avail_w / span_x, avail_h / span_y);
    b.offset_x = margin + (avail_w - span_x * b.scale) * 0.5f - b.min_x * b.scale;
    b.offset_y = margin + (avail_h - span_y * b.scale) * 0.5f - b.min_y * b.scale;

    return b;
}

/* #############################################################################
 * # [SECTION] SVG Creation
 * #############################################################################
 */
VAST_API void vast_svg_header(vast_sb *sb, vast_svg_dimensions dimension)
{
    vast_sb_s8(sb, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    vast_sb_s8(sb, "<svg xmlns=\"http://www.w3.org/2000/svg\"\n");
    vast_sb_s8(sb, "     width=\"");
    vast_sb_i32(sb, (i32)dimension.width);
    vast_sb_s8(sb, "\"\n");
    vast_sb_s8(sb, "     height=\"");
    vast_sb_i32(sb, (i32)dimension.height);
    vast_sb_s8(sb, "\"\n");
    vast_sb_s8(sb, "     viewBox=\"0 0 ");
    vast_sb_i32(sb, (i32)dimension.width);
    vast_sb_s8(sb, " ");
    vast_sb_i32(sb, (i32)dimension.height);
    vast_sb_s8(sb, "\">\n\n");

    vast_sb_s8(sb, "     <rect x=\"0\" y=\"0\"");
    vast_sb_s8(sb, " width=\"");
    vast_sb_i32(sb, (i32)dimension.width);
    vast_sb_s8(sb, "\"");
    vast_sb_s8(sb, " height=\"");
    vast_sb_i32(sb, (i32)dimension.height);
    vast_sb_s8(sb, "\"");
    vast_sb_s8(sb, " fill=\"black\"/>\n");
}

VAST_API void vast_svg_footer(vast_sb *sb)
{
    vast_sb_s8(sb, "</svg>\n\0");
}

VAST_API void vast_svg_emit_line(
    vast_sb *sb,
    vast_vec2 a,
    vast_vec2 b,
    s8 *stroke,
    s8 *stroke_width)
{
    if (!sb || !sb->buffer || sb->length + 128 >= sb->size)
    {
        return;
    }

    vast_sb_s8(sb, "     <line x1=\"");
    vast_sb_i32(sb, (i32)vast_roundf(a.x));
    vast_sb_s8(sb, "\" y1=\"");
    vast_sb_i32(sb, (i32)vast_roundf(a.y));
    vast_sb_s8(sb, "\" x2=\"");
    vast_sb_i32(sb, (i32)vast_roundf(b.x));
    vast_sb_s8(sb, "\" y2=\"");
    vast_sb_i32(sb, (i32)vast_roundf(b.y));
    vast_sb_s8(sb, "\" stroke=\"");
    vast_sb_s8(sb, (s8 *)stroke);
    vast_sb_s8(sb, "\" stroke-width=\"");
    vast_sb_s8(sb, (s8 *)stroke_width);
    vast_sb_s8(sb, "\"/>\n");
}

VAST_API void vast_svg_emit_path_segment(
    vast_sb *sb,
    vast_vec2 a,
    vast_vec2 b,
    s8 *stroke,
    s8 *stroke_width)
{
    if (!sb || !sb->buffer || sb->length + 128 >= sb->size)
    {
        return;
    }

    vast_sb_s8(sb, "     <path d=\"M");
    vast_sb_i32(sb, (i32)vast_roundf(a.x));
    vast_sb_s8(sb, " ");
    vast_sb_i32(sb, (i32)vast_roundf(a.y));
    vast_sb_s8(sb, " L");
    vast_sb_i32(sb, (i32)vast_roundf(b.x));
    vast_sb_s8(sb, " ");
    vast_sb_i32(sb, (i32)vast_roundf(b.y));
    vast_sb_s8(sb, "\" fill=\"none\" stroke=\"");
    vast_sb_s8(sb, (s8 *)stroke);
    vast_sb_s8(sb, "\" stroke-width=\"");
    vast_sb_s8(sb, (s8 *)stroke_width);
    vast_sb_s8(sb, "\"/>\n");
}

VAST_API void vast_svg_export_tile_overview_wireframe(
    vast_sb *sb,
    vast_svg_dimensions dim,
    f32 *heightmap_data,
    u32 grid_width,
    u32 grid_height,
    u32 step,
    f32 origin_x,
    f32 origin_z,
    f32 tile_world_size)
{
    u32 gz;
    u32 gx;
    u32 i;
    u32 sample_count;
    f32 cell_x;
    f32 cell_z;
    f32 min_h;
    f32 max_h;
    f32 mid_h;
    f32 cx;
    f32 cz;
    f32 dist;
    vast_vec3 eye;
    vast_vec3 target;
    vast_mat4x4 view;
    vast_mat4x4 proj;
    vast_mat4x4 vp;
    vast_svg_bounds bounds;

    if (!sb || !sb->buffer || !heightmap_data || grid_width < 2u || grid_height < 2u)
    {
        return;
    }

    step = (step == 0u) ? 1u : step;
    sample_count = grid_width * grid_height;
    min_h = heightmap_data[0];
    max_h = heightmap_data[0];

    for (i = 1u; i < sample_count; ++i)
    {
        f32 h = heightmap_data[i];
        min_h = vast_minf(min_h, h);
        max_h = vast_maxf(max_h, h);
    }

    mid_h = vast_lerpf(min_h, max_h, 0.5f);
    cx = origin_x + tile_world_size * 0.5f;
    cz = origin_z + tile_world_size * 0.5f;

    dist = tile_world_size * 1.15f;
    eye = vast_vec3_init(cx - dist * 0.95f, mid_h + dist * 0.22f, cz + dist * 0.95f);
    target = vast_vec3_init(cx, mid_h, cz);

    view = vast_mat4x4_look_at(eye, target, vast_vec3_init(0.0f, 1.0f, 0.0f));
    proj = vast_mat4x4_perspective(VAST_DEG_TO_RAD(45.0f), (f32)dim.width / (f32)dim.height, 0.1f, dist * 8.0f);
    vp = vast_mat4x4_mul(proj, view);

    cell_x = tile_world_size / (f32)(grid_width - 1u);
    cell_z = tile_world_size / (f32)(grid_height - 1u);

    bounds = vast_svg_compute_bounds(vp, dim, heightmap_data, grid_width, grid_height, step, origin_x, origin_z, cell_x, cell_z, 16.0f);

    if (!bounds.valid)
    {
        return;
    }

    for (gz = 0u; gz < grid_height; gz += step)
    {
        for (gx = 0u; gx < grid_width; gx += step)
        {
            u32 idx = gz * grid_width + gx;
            f32 wx = origin_x + (f32)gx * cell_x;
            f32 wz = origin_z + (f32)gz * cell_z;
            f32 wy = heightmap_data[idx];
            vast_vec2 raw0;
            vast_vec2 rawx;
            vast_vec2 rawz;
            vast_vec2 p0;
            vast_vec2 px;
            vast_vec2 pz;
            u8 has_x = (gx + step < grid_width) ? 1u : 0u;
            u8 has_z = (gz + step < grid_height) ? 1u : 0u;
            u8 valid_x = 0u;
            u8 valid_z = 0u;

            if (!vast_svg_project_raw(vp, wx, wy, wz, &raw0))
            {
                continue;
            }

            p0 = vast_svg_apply_bounds(raw0, &bounds);

            if (has_x)
            {
                u32 idx_x = gz * grid_width + (gx + step);
                f32 wx_next = origin_x + (f32)(gx + step) * cell_x;
                valid_x = vast_svg_project_raw(vp, wx_next, heightmap_data[idx_x], wz, &rawx);
                if (valid_x)
                {
                    px = vast_svg_apply_bounds(rawx, &bounds);
                }
            }

            if (has_z)
            {
                u32 idx_z = (gz + step) * grid_width + gx;
                f32 wz_next = origin_z + (f32)(gz + step) * cell_z;
                valid_z = vast_svg_project_raw(vp, wx, heightmap_data[idx_z], wz_next, &rawz);
                if (valid_z)
                {
                    pz = vast_svg_apply_bounds(rawz, &bounds);
                }
            }

            /* Culling
            if (has_x && has_z && valid_x && valid_z)
            {
                if (vast_svg_cross2d(p0, px, pz) < 0.0f)
                {
                    continue;
                }
            }
            */

            if (has_x && valid_x)
            {
                vast_svg_emit_path_segment(sb, p0, px, (s8 *)"#00ff88", (s8 *)"0.4");
            }

            if (has_z && valid_z)
            {
                vast_svg_emit_path_segment(sb, p0, pz, (s8 *)"#00aaff", (s8 *)"0.4");
            }
        }
    }

    (void)vast_svg_emit_line;
}

#endif /* VAST_SVG_H */