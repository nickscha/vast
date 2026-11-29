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

typedef enum vast_svg_normal_channel
{
    VAST_SVG_NORM_RED = 0,
    VAST_SVG_NORM_GREEN = 1,
    VAST_SVG_NORM_BLUE = 2

} vast_svg_normal_channel;

static vast_svg_dimensions vast_svg_dimensions_a3_landscape = {420, 297};

/* #############################################################################
 * # [SECTION] Helper Functions
 * #############################################################################
 */
VAST_API VAST_INLINE f32 vast_svg_cross2d(vast_vec2 a, vast_vec2 b, vast_vec2 c)
{
    return vast_vec2_cross(vast_vec2_sub(b, a), vast_vec2_sub(c, a));
}

VAST_API u8 vast_svg_project(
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

    /* Flip Y */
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

            if (!vast_svg_project(vp, wx, heightmap_data[idx], wz, &p))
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

VAST_API void vast_svg_write_hex_u8(vast_sb *sb, u8 v)
{
    static s8 hex_chars[] = "0123456789abcdef";
    s8 out[3];

    out[0] = hex_chars[(v >> 4) & 0x0Fu];
    out[1] = hex_chars[v & 0x0Fu];
    out[2] = '\0';
    vast_sb_s8(sb, out);
}

VAST_API u32 vast_svg_dominant_normal_channel(
    u8 *normalmap_data,
    u32 nm_width,
    u32 nm_height,
    u32 gx,
    u32 gz,
    u32 grid_width,
    u32 grid_height)
{
    f32 nx;
    f32 ny;
    f32 nz;
    f32 ax;
    f32 ay;
    f32 az;
    u32 px_x;
    u32 px_z;
    u32 idx;

    if (!normalmap_data || nm_width == 0u || nm_height == 0u || grid_width < 2u || grid_height < 2u)
    {
        return (u32)VAST_SVG_NORM_GREEN;
    }

    px_x = (u32)vast_clampf(((f32)gx / (f32)(grid_width - 1u)) * (f32)(nm_width - 1u) + 0.5f, 0.0f, (f32)(nm_width - 1u));
    px_z = (u32)vast_clampf(((f32)gz / (f32)(grid_height - 1u)) * (f32)(nm_height - 1u) + 0.5f, 0.0f, (f32)(nm_height - 1u));
    idx = (px_z * nm_width + px_x) * 3u;

    nx = ((f32)normalmap_data[idx + 0u]) * (2.0f / 255.0f) - 1.0f;
    ny = ((f32)normalmap_data[idx + 1u]) * (2.0f / 255.0f) - 1.0f;
    nz = ((f32)normalmap_data[idx + 2u]) * (2.0f / 255.0f) - 1.0f;

    ax = vast_absf(nx);
    ay = vast_absf(ny);
    az = vast_absf(nz);

    if (ax >= ay && ax >= az)
    {
        return (u32)VAST_SVG_NORM_RED;
    }

    if (ay >= ax && ay >= az)
    {
        return (u32)VAST_SVG_NORM_GREEN;
    }

    return (u32)VAST_SVG_NORM_BLUE;
}

VAST_API s8 *vast_svg_normal_color_hex(u32 channel)
{
    switch (channel)
    {
    case VAST_SVG_NORM_RED:
        return (s8 *)"#ff2222";
    case VAST_SVG_NORM_GREEN:
        return (s8 *)"#22ff55";
    case VAST_SVG_NORM_BLUE:
        return (s8 *)"#2288ff";
    default:
        return (s8 *)"#22ff55";
    }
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

VAST_API void vast_svg_path_open(
    vast_sb *sb,
    vast_vec2 start,
    s8 *fill,
    s8 *stroke,
    s8 *stroke_width)
{
    if (!sb || !sb->buffer || sb->length + 128 >= sb->size)
    {
        return;
    }

    vast_sb_s8(sb, "     <path fill=\"");
    vast_sb_s8(sb, fill ? fill : (s8 *)"none");
    vast_sb_s8(sb, "\" stroke=\"");
    vast_sb_s8(sb, stroke ? stroke : (s8 *)"none");
    vast_sb_s8(sb, "\" stroke-width=\"");
    vast_sb_s8(sb, stroke_width ? stroke_width : (s8 *)"0.4");
    vast_sb_s8(sb, "\" d=\"M");
    vast_sb_i32(sb, (i32)vast_roundf(start.x));
    vast_sb_s8(sb, " ");
    vast_sb_i32(sb, (i32)vast_roundf(start.y));
}

VAST_API void vast_svg_path_line_to(
    vast_sb *sb,
    vast_vec2 pt)
{
    if (!sb || !sb->buffer || sb->length + 64 >= sb->size)
    {
        return;
    }

    vast_sb_s8(sb, " L");
    vast_sb_i32(sb, (i32)vast_roundf(pt.x));
    vast_sb_s8(sb, " ");
    vast_sb_i32(sb, (i32)vast_roundf(pt.y));
}

VAST_API void vast_svg_path_close(vast_sb *sb)
{
    if (!sb || !sb->buffer || sb->length + 16 >= sb->size)
    {
        return;
    }

    vast_sb_s8(sb, " Z\"/>\n");
}

VAST_API void vast_svg_path_stroke_close(vast_sb *sb)
{
    if (!sb || !sb->buffer || sb->length + 16 >= sb->size)
    {
        return;
    }

    vast_sb_s8(sb, "\"/>\n");
}

VAST_API void vast_svg_emit_segment_path(
    vast_sb *sb,
    vast_vec2 a,
    vast_vec2 b,
    s8 *stroke,
    s8 *stroke_width)
{
    vast_svg_path_open(sb, a, (s8 *)"none", stroke, stroke_width);
    vast_svg_path_line_to(sb, b);
    vast_svg_path_stroke_close(sb);
}

VAST_API void vast_svg_emit_filled_triangle_path(
    vast_sb *sb,
    vast_vec2 a,
    vast_vec2 b,
    vast_vec2 c,
    s8 *fill,
    s8 *stroke,
    s8 *stroke_width)
{
    vast_svg_path_open(sb, a, fill, stroke, stroke_width);
    vast_svg_path_line_to(sb, b);
    vast_svg_path_line_to(sb, c);
    vast_svg_path_close(sb);
}

VAST_API vast_vec3 vast_svg_calculate_height_stats(f32 *heightmap_data, u32 width, u32 height)
{

    u32 count = width * height;

    f32 min_h = heightmap_data[0];
    f32 max_h = heightmap_data[0];
    f32 mid_h;

    u32 i;

    for (i = 1; i < count; ++i)
    {
        f32 h = heightmap_data[i];
        min_h = vast_minf(min_h, h);
        max_h = vast_maxf(max_h, h);
    }

    mid_h = vast_lerpf(min_h, max_h, 0.5f);

    return vast_vec3_init(min_h, max_h, mid_h);
}

VAST_API vast_mat4x4 vast_svg_calculate_view_projection(vast_svg_dimensions dim, f32 mid_h, f32 origin_x, f32 origin_z, f32 tile_world_size)
{
    f32 cx = origin_x + tile_world_size * 0.5f;
    f32 cz = origin_z + tile_world_size * 0.5f;
    f32 dist = tile_world_size * 1.15f;

    vast_vec3 eye = vast_vec3_init(cx - dist * 0.45f, mid_h + dist * 0.22f, cz + dist * 0.95f);
    vast_vec3 target = vast_vec3_init(cx, mid_h, cz);
    vast_mat4x4 view = vast_mat4x4_look_at(eye, target, vast_vec3_up);
    vast_mat4x4 proj = vast_mat4x4_perspective(VAST_DEG_TO_RAD(45.0f), (f32)dim.width / (f32)dim.height, 0.1f, dist * 8.0f);
    vast_mat4x4 view_proj = vast_mat4x4_mul(proj, view);

    return view_proj;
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
    f32 cell_x = tile_world_size / (f32)(grid_width - 1u);
    f32 cell_z = tile_world_size / (f32)(grid_height - 1u);
    f32 mid_h = vast_svg_calculate_height_stats(heightmap_data, grid_width, grid_height).z;
    vast_mat4x4 vp = vast_svg_calculate_view_projection(dim, mid_h, origin_x, origin_z, tile_world_size);

    vast_svg_bounds bounds;

    if (!sb || !sb->buffer || !heightmap_data || grid_width < 2u || grid_height < 2u || step < 1)
    {
        return;
    }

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

            if (!vast_svg_project(vp, wx, wy, wz, &raw0))
            {
                continue;
            }

            p0 = vast_svg_apply_bounds(raw0, &bounds);

            if (has_x)
            {
                u32 idx_x = gz * grid_width + (gx + step);
                f32 wx_next = origin_x + (f32)(gx + step) * cell_x;

                valid_x = vast_svg_project(vp, wx_next, heightmap_data[idx_x], wz, &rawx);
                if (valid_x)
                {
                    px = vast_svg_apply_bounds(rawx, &bounds);
                }
            }

            if (has_z)
            {
                u32 idx_z = (gz + step) * grid_width + gx;
                f32 wz_next = origin_z + (f32)(gz + step) * cell_z;

                valid_z = vast_svg_project(vp, wx, heightmap_data[idx_z], wz_next, &rawz);
                if (valid_z)
                {
                    pz = vast_svg_apply_bounds(rawz, &bounds);
                }
            }

            if (has_x && valid_x)
            {
                vast_svg_emit_segment_path(sb, p0, px, (s8 *)"#FFFFFF", (s8 *)"0.4");
            }

            if (has_z && valid_z)
            {
                vast_svg_emit_segment_path(sb, p0, pz, (s8 *)"#FFFFFF", (s8 *)"0.4");
            }
        }
    }

    (void)vast_svg_cross2d;
    (void)vast_svg_write_hex_u8;
    (void)vast_svg_dominant_normal_channel;
    (void)vast_svg_normal_color_hex;
    (void)vast_svg_emit_filled_triangle_path;
}

VAST_API void vast_svg_export_tile_overview(
    vast_sb *sb,
    vast_svg_dimensions dim,
    f32 *heightmap_data,
    u8 *normalmap_data,
    u32 nm_width,
    u32 nm_height,
    u32 grid_width,
    u32 grid_height,
    u32 step,
    f32 origin_x,
    f32 origin_z,
    f32 tile_world_size)
{
    u32 gz;
    u32 gx;
    f32 cell_x = tile_world_size / (f32)(grid_width - 1u);
    f32 cell_z = tile_world_size / (f32)(grid_height - 1u);
    f32 mid_h = vast_svg_calculate_height_stats(heightmap_data, grid_width, grid_height).z;
    vast_mat4x4 vp = vast_svg_calculate_view_projection(dim, mid_h, origin_x, origin_z, tile_world_size);

    vast_svg_bounds bounds;

    if (!sb || !sb->buffer || !heightmap_data || grid_width < 2u || grid_height < 2u || step < 1u)
    {
        return;
    }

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

            if (!vast_svg_project(vp, wx, wy, wz, &raw0))
            {
                continue;
            }

            p0 = vast_svg_apply_bounds(raw0, &bounds);

            if (has_x)
            {
                u32 idx_x = gz * grid_width + (gx + step);
                f32 wx_next = origin_x + (f32)(gx + step) * cell_x;

                valid_x = vast_svg_project(vp, wx_next, heightmap_data[idx_x], wz, &rawx);
                if (valid_x)
                {
                    px = vast_svg_apply_bounds(rawx, &bounds);
                }
            }

            if (has_z)
            {
                u32 idx_z = (gz + step) * grid_width + gx;
                f32 wz_next = origin_z + (f32)(gz + step) * cell_z;

                valid_z = vast_svg_project(vp, wx, heightmap_data[idx_z], wz_next, &rawz);
                if (valid_z)
                {
                    pz = vast_svg_apply_bounds(rawz, &bounds);
                }
            }

            if (has_x && has_z && valid_x && valid_z)
            {
                u32 idx_xz = (gz + step) * grid_width + (gx + step);
                f32 wx_next = origin_x + (f32)(gx + step) * cell_x;
                f32 wz_next = origin_z + (f32)(gz + step) * cell_z;
                vast_vec2 raw_xz;
                vast_vec2 pxz;
                u8 valid_xz = vast_svg_project(vp, wx_next, heightmap_data[idx_xz], wz_next, &raw_xz);

                if (valid_xz)
                {
                    u32 chan = vast_svg_dominant_normal_channel(normalmap_data, nm_width, nm_height, gx, gz, grid_width, grid_height);
                    s8 *col = (s8 *)vast_svg_normal_color_hex(chan);

                    pxz = vast_svg_apply_bounds(raw_xz, &bounds);

                    vast_svg_emit_filled_triangle_path(sb, p0, px, pz, col, (s8 *)"#111111", (s8 *)"0.25");
                    vast_svg_emit_filled_triangle_path(sb, px, pxz, pz, col, (s8 *)"#111111", (s8 *)"0.25");
                }
            }
        }
    }
}

VAST_API void vast_svg_export_tile_flow_lines(
    vast_sb *sb,
    vast_svg_dimensions dim,
    f32 *heightmap_data,
    u32 grid_width,
    u32 grid_height,
    u32 row_step,
    u32 sample_step,
    f32 origin_x,
    f32 origin_z,
    f32 tile_world_size,
    s8 *stroke,
    s8 *stroke_width)
{
    u32 gz;
    u32 gx;
    u32 row_idx;
    f32 cell_x = tile_world_size / (f32)(grid_width - 1u);
    f32 cell_z = tile_world_size / (f32)(grid_height - 1u);
    f32 mid_h = vast_svg_calculate_height_stats(heightmap_data, grid_width, grid_height).z;
    vast_mat4x4 vp = vast_svg_calculate_view_projection(dim, mid_h, origin_x, origin_z, tile_world_size);
    vast_svg_bounds bounds;

    if (!sb || !sb->buffer || !heightmap_data || grid_width < 2u || grid_height < 2u)
    {
        return;
    }

    if (row_step < 1u)
    {
        row_step = 1u;
    }

    if (sample_step < 1u)
    {
        sample_step = 1u;
    }

    bounds = vast_svg_compute_bounds(vp, dim, heightmap_data, grid_width, grid_height, sample_step, origin_x, origin_z, cell_x, cell_z, 16.0f);

    if (!bounds.valid)
    {
        return;
    }

    row_idx = 0u;

    for (gz = 0u; gz < grid_height; gz += row_step)
    {
        u8 path_started = 0u;
        u8 reverse = (row_idx & 1u) ? 1u : 0u;
        u32 last_gx = ((grid_width - 1u) / sample_step) * sample_step;
        f32 wz = origin_z + (f32)gz * cell_z;

        for (gx = 0u; gx <= last_gx; gx += sample_step)
        {
            u32 cur_gx = reverse ? (last_gx - gx) : gx;
            u32 idx = gz * grid_width + cur_gx;
            f32 wx = origin_x + (f32)cur_gx * cell_x;
            f32 wy = heightmap_data[idx];
            vast_vec2 raw;
            vast_vec2 pt;

            if (!vast_svg_project(vp, wx, wy, wz, &raw))
            {
                if (path_started)
                {
                    vast_svg_path_stroke_close(sb);
                    path_started = 0u;
                }
                continue;
            }

            pt = vast_svg_apply_bounds(raw, &bounds);

            if (!path_started)
            {
                vast_svg_path_open(sb, pt, (s8 *)"none", stroke, stroke_width);
                path_started = 1u;
            }
            else
            {
                vast_svg_path_line_to(sb, pt);
            }
        }

        if (path_started)
        {
            vast_svg_path_stroke_close(sb);
        }

        ++row_idx;
    }
}

VAST_API void vast_svg_path_quad_to(
    vast_sb *sb,
    vast_vec2 ctrl,
    vast_vec2 end)
{
    if (!sb || !sb->buffer || sb->length + 96 >= sb->size)
    {
        return;
    }

    vast_sb_s8(sb, (s8 *)" Q");
    vast_sb_i32(sb, (i32)vast_roundf(ctrl.x));
    vast_sb_s8(sb, (s8 *)" ");
    vast_sb_i32(sb, (i32)vast_roundf(ctrl.y));
    vast_sb_s8(sb, (s8 *)" ");
    vast_sb_i32(sb, (i32)vast_roundf(end.x));
    vast_sb_s8(sb, (s8 *)" ");
    vast_sb_i32(sb, (i32)vast_roundf(end.y));
}

static vast_vec2 vast_svg_midpoint2(vast_vec2 a, vast_vec2 b)
{
    return vast_vec2_init((a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f);
}

VAST_API void vast_svg_export_tile_flow_lines_smooth(
    vast_sb *sb,
    vast_svg_dimensions dim,
    f32 *heightmap_data,
    u32 grid_width,
    u32 grid_height,
    u32 row_step,
    u32 sample_step,
    f32 origin_x,
    f32 origin_z,
    f32 tile_world_size,
    s8 *stroke,
    s8 *stroke_width)
{
    u32 gz;
    u32 gx;
    u32 row_idx;
    f32 cell_x = tile_world_size / (f32)(grid_width - 1u);
    f32 cell_z = tile_world_size / (f32)(grid_height - 1u);
    f32 mid_h = vast_svg_calculate_height_stats(heightmap_data, grid_width, grid_height).z;
    vast_mat4x4 vp = vast_svg_calculate_view_projection(dim, mid_h, origin_x, origin_z, tile_world_size);
    vast_svg_bounds bounds;

    if (!sb || !sb->buffer || !heightmap_data || grid_width < 2u || grid_height < 2u)
    {
        return;
    }

    if (row_step < 1u)
    {
        row_step = 1u;
    }

    if (sample_step < 1u)
    {
        sample_step = 1u;
    }

    bounds = vast_svg_compute_bounds(vp, dim, heightmap_data, grid_width, grid_height, sample_step, origin_x, origin_z, cell_x, cell_z, 16.0f);

    if (!bounds.valid)
    {
        return;
    }

    row_idx = 0u;

    for (gz = 0u; gz < grid_height; gz += row_step)
    {
        u8 point_count = 0u;
        u8 reverse = (row_idx & 1u) ? 1u : 0u;
        u32 last_gx = ((grid_width - 1u) / sample_step) * sample_step;
        f32 wz = origin_z + (f32)gz * cell_z;
        vast_vec2 prev_pt;
        vast_vec2 ctrl_pt;

        prev_pt = vast_vec2_init(0.0f, 0.0f);
        ctrl_pt = vast_vec2_init(0.0f, 0.0f);

        for (gx = 0u; gx <= last_gx; gx += sample_step)
        {
            u32 cur_gx = reverse ? (last_gx - gx) : gx;
            u32 idx = gz * grid_width + cur_gx;
            f32 wx = origin_x + (f32)cur_gx * cell_x;
            f32 wy = heightmap_data[idx];
            vast_vec2 raw;
            vast_vec2 pt;

            if (!vast_svg_project(vp, wx, wy, wz, &raw))
            {
                if (point_count == 1u)
                {
                    vast_svg_path_stroke_close(sb);
                }
                else if (point_count >= 2u)
                {
                    vast_svg_path_line_to(sb, prev_pt);
                    vast_svg_path_stroke_close(sb);
                }

                point_count = 0u;
                continue;
            }

            pt = vast_svg_apply_bounds(raw, &bounds);

            if (point_count == 0u)
            {
                vast_svg_path_open(sb, pt, (s8 *)"none", stroke, stroke_width);
                prev_pt = pt;
                point_count = 1u;
            }
            else if (point_count == 1u)
            {
                vast_vec2 mid = vast_svg_midpoint2(prev_pt, pt);
                vast_svg_path_line_to(sb, mid);
                ctrl_pt = pt;
                prev_pt = pt;
                point_count = 2u;
            }
            else
            {
                vast_vec2 mid = vast_svg_midpoint2(ctrl_pt, pt);
                vast_svg_path_quad_to(sb, ctrl_pt, mid);
                ctrl_pt = pt;
                prev_pt = pt;
                point_count = 3u;
            }
        }

        if (point_count == 1u)
        {
            vast_svg_path_stroke_close(sb);
        }
        else if (point_count >= 2u)
        {
            vast_svg_path_line_to(sb, prev_pt);
            vast_svg_path_stroke_close(sb);
        }

        ++row_idx;
    }
}

#endif /* VAST_SVG_H */