#ifndef VAST_RENDERER_UI_H
#define VAST_RENDERER_UI_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h"               /* Basic types (u8, u32, ...)    */
#include "vast.h"                     /* Platform State                */
#include "vast_assets.h"              /* Asset Loading                 */
#include "vast_state.h"               /* Vast state struct             */
#include "vast_ui.h"                  /* Immediate Mode UI API         */
#include "vast_profiler.h"            /* Profiler metrics              */
#include "vast_math_linear_algebra.h" /* Linear Algebra                */
#include "vast_camera.h"              /* Camera                        */
#include "vast_string_builder.h"      /* String parsing                */

/* #############################################################################
 * # [SECTION] UI Color definitions
 * #############################################################################
 */
/* clang-format off */
#define VAST_UI_COLOR_TEXT        0xFFFFFFFF
#define VAST_UI_COLOR_TEXT_LIGHT  0xFFAAAAAA
#define VAST_UI_COLOR_TEXT_WARN   0xFF00AAFF
#define VAST_UI_COLOR_TEXT_ERROR  0xFF3333FF
#define VAST_UI_COLOR_PANEL       0xEE1E1E26
#define VAST_UI_COLOR_PANEL_LIGHT 0xFF333344
#define VAST_UI_COLOR_ACTIVE      0xFF006600
#define VAST_UI_COLOR_INACTIVE    0xFF000066
/* clang-format on */

/* #############################################################################
 * # [SECTION] UI Renderer
 * #############################################################################
 */
VAST_API VAST_INLINE void vast_ui_limit_s8(s8 *str, u32 max_length)
{
    u32 i = 0;

    while (i < max_length && str[i] != '\0')
    {
        i++;
    }

    str[i] = '\0';
}

VAST_API VAST_INLINE u32 vast_ui_color_darken(u32 color, f32 factor)
{
    u32 a = color & 0xFF000000u;
    u32 b = (u32)((f32)((color >> 16) & 0xFFu) * factor);
    u32 g = (u32)((f32)((color >> 8) & 0xFFu) * factor);
    u32 r = (u32)((f32)(color & 0xFFu) * factor);

    if (b > 0xFFu)
    {
        b = 0xFFu;
    }

    if (g > 0xFFu)
    {
        g = 0xFFu;
    }

    if (r > 0xFFu)
    {
        r = 0xFFu;
    }

    return a | ((b & 0xFFu) << 16) | ((g & 0xFFu) << 8) | (r & 0xFFu);
}

VAST_API VAST_INLINE u32 vast_ui_color_lerp(u32 rgba_a, u32 rgba_b, f32 t)
{
    u32 r0, g0, b0, a0;
    u32 r1, g1, b1, a1;
    u32 r, g, b, a;

    if (t <= 0.0f)
    {
        return rgba_a;
    }
    if (t >= 1.0f)
    {
        return rgba_b;
    }

    r0 = rgba_a & 0xFFu;
    g0 = (rgba_a >> 8) & 0xFFu;
    b0 = (rgba_a >> 16) & 0xFFu;
    a0 = (rgba_a >> 24) & 0xFFu;

    r1 = rgba_b & 0xFFu;
    g1 = (rgba_b >> 8) & 0xFFu;
    b1 = (rgba_b >> 16) & 0xFFu;
    a1 = (rgba_b >> 24) & 0xFFu;

    r = (u32)((f32)r0 + ((f32)r1 - (f32)r0) * t + 0.5f);
    g = (u32)((f32)g0 + ((f32)g1 - (f32)g0) * t + 0.5f);
    b = (u32)((f32)b0 + ((f32)b1 - (f32)b0) * t + 0.5f);
    a = (u32)((f32)a0 + ((f32)a1 - (f32)a0) * t + 0.5f);

    return (a << 24) | (b << 16) | (g << 8) | r;
}

VAST_API void vast_ui_window_tile(vast_platform_state *platform_state, vast_state *state, vast_ui_context *ui_ctx)
{
    static s8 buffer[512];
    vast_sb sb = {sizeof(buffer), 0, buffer};

    vast_vec4 tile_bounds = vast_tile_calculate_bounds(state->camera.position.x, state->camera.position.z, state->tiles.world_size);

    f32 win_w = 210.0f;
    f32 win_h = 320.0f;
    f32 win_x = (f32)platform_state->window.width - win_w;
    f32 win_y = 120.0f;

    vast_ui_result header = vast_ui_drag_header(ui_ctx, 40, &win_x, &win_y, win_w, win_h, ui_ctx->font_size);
    vast_ui_result panel = vast_ui_panel_begin(ui_ctx, vast_ui_rect_init(win_x, win_y, win_w, win_h));

    vast_ui_push_rect(ui_ctx, panel, VAST_UI_COLOR_PANEL);
    vast_ui_push_rect(ui_ctx, header, VAST_UI_COLOR_PANEL_LIGHT);
    vast_ui_push_text(ui_ctx, "Tile Info", header.rect, VAST_UI_COLOR_TEXT);

    (void)state;

    /* Space past header */
    ui_ctx->cursor_y += ui_ctx->font_size;

    vast_sb_s8_pad(&sb, "Name", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8_pad(&sb, "Value", 10, ' ', VAST_SB_PAD_LEFT);
    vast_sb_s8(&sb, "\0");
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT_LIGHT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "origin_x", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_i32_pad(&sb, state->tiles.origin_x, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "origin_z", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_i32_pad(&sb, state->tiles.origin_z, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "cam_x", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_i32_pad(&sb, state->tiles.camera_x, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "cam_z", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_i32_pad(&sb, state->tiles.camera_z, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "cam_index", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_i32_pad(&sb, (i32)vast_tile_index(state->tiles.camera_x, state->tiles.camera_z), 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "tile_size", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_f64_pad(&sb, (f64)state->tiles.world_size, 4, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "lod_max", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_i32_pad(&sb, state->tiles.tile_lod_max, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "dirty_count", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_i32_pad(&sb, state->tiles.dirty_indices_count, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "x_min", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_f64_pad(&sb, (f64)tile_bounds.x, 4, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "x_max", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_f64_pad(&sb, (f64)tile_bounds.y, 4, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "z_min", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_f64_pad(&sb, (f64)tile_bounds.z, 4, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "z_max", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_f64_pad(&sb, (f64)tile_bounds.w, 4, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "tiles_total", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_f64_pad(&sb, (f64)VAST_TILES_TOTAL, 4, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_sb_s8_pad(&sb, "tiles_vis.", 12, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_i32_pad(&sb, (i32)state->tiles.tile_visible_count, 10, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_ui_panel_end(ui_ctx);
}

VAST_API void vast_ui_button_render_toogle(
    vast_platform_state *platform_state,
    vast_state *state,
    vast_ui_context *ui_ctx,
    u32 button_id,
    s8 *button_text,
    u8 *state_flag,
    u32 draw_calls,
    f32 width,
    u32 num_width)
{
    static s8 buffer[64];

    vast_sb sb = {0};
    sb.buffer = buffer;
    sb.size = sizeof(buffer);
    sb.length = 0;

    (void)platform_state;
    (void)state;

    {
        vast_ui_result btn = vast_ui_button(ui_ctx, button_id, vast_ui_rect_init(0.0f, 0.0f, width * ui_ctx->font_size * ui_ctx->font_advance_factor, ui_ctx->font_size));

        u32 btn_color = *state_flag ? VAST_UI_COLOR_ACTIVE : VAST_UI_COLOR_INACTIVE;

        if (btn.state & VAST_UI_STATE_HOVER)
        {
            btn_color = vast_ui_color_darken(btn_color, 0.8f);
        }

        if (btn.state & VAST_UI_STATE_PRESSED)
        {
            *state_flag = !*state_flag;
        }

        vast_ui_push_rect(ui_ctx, btn, btn_color);

        vast_sb_s8_pad(&sb, button_text, (u32)width, ' ', VAST_SB_PAD_RIGHT);
        vast_sb_s8(&sb, "  ");
        vast_sb_i32_pad(&sb, (i32)draw_calls, num_width, ' ', VAST_SB_PAD_LEFT);
        vast_ui_push_text(ui_ctx, sb.buffer, btn.rect, VAST_UI_COLOR_TEXT);

        sb.length = 0;
    }
}

VAST_API void vast_ui_window_world(vast_platform_state *platform_state, vast_state *state, vast_ui_context *ui_ctx)
{
    static s8 buffer[128];
    vast_sb sb = {0};

    f32 panel_y = 285.0f;
    f32 panel_w = 548.0f;
    f32 panel_x = (f32)platform_state->window.width - panel_w;
    f32 panel_h = 280.0f;

    u32 col_1_w = 12;
    i32 fdec = 2;
    u32 fw = 7;

    vast_ui_result panel = vast_ui_panel_begin(ui_ctx, vast_ui_rect_init(panel_x, panel_y, panel_w, panel_h));
    vast_ui_push_rect(ui_ctx, panel, VAST_UI_COLOR_PANEL);
    vast_ui_push_text(ui_ctx, "World Data", panel.rect, VAST_UI_COLOR_TEXT_LIGHT);

    sb.buffer = buffer;
    sb.size = sizeof(buffer);
    sb.length = 0;

    /* Spacer */
    ui_ctx->cursor_y += ui_ctx->font_size;

    /* Camera Position */
    vast_sb_s8_pad(&sb, "Cam. Pos", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->camera.position.x, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_sb_s8(&sb, "/");
    vast_sb_f64_pad(&sb, (f64)state->camera.position.y, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_sb_s8(&sb, "/");
    vast_sb_f64_pad(&sb, (f64)state->camera.position.z, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Sun Direction */
    vast_sb_s8_pad(&sb, "Sun Dir", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->sun_direction.x, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_sb_s8(&sb, "/");
    vast_sb_f64_pad(&sb, (f64)state->sun_direction.y, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_sb_s8(&sb, "/");
    vast_sb_f64_pad(&sb, (f64)state->sun_direction.z, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Wind Direction */
    vast_sb_s8_pad(&sb, "Wind Dir", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->wind_direction.x, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_sb_s8(&sb, "/");
    vast_sb_f64_pad(&sb, (f64)state->wind_direction.y, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_sb_s8(&sb, "/");
    vast_sb_f64_pad(&sb, (f64)state->wind_direction.z, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Cam Speed */
    vast_sb_s8_pad(&sb, "Cam. Speed", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->camera_speed, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Cam Speed Slider */
    {
        vast_ui_result slider = vast_ui_slider(
            ui_ctx,
            303,
            vast_ui_rect_init(
                (f32)(col_1_w + 2) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                0.0f,
                (f32)(fw + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor * 3,
                ui_ctx->font_size * 0.5f),
            &state->camera_speed,
            10.0f,                     /* min */
            1000.0f,                   /* max */
            10.0f,                     /* step (0.0f for continuous) */
            VAST_UI_COLOR_PANEL_LIGHT, /* track */
            VAST_UI_COLOR_TEXT_WARN,   /* fill */
            VAST_UI_COLOR_TEXT         /* thumb */
        );

        if (slider.state & VAST_UI_STATE_HOVER)
        {
            vast_ui_rect hover_text = slider.rect;
            hover_text.y -= ui_ctx->font_size * 0.5f * 0.5f;
            hover_text.x += slider.rect.w + ui_ctx->font_size;
            vast_ui_push_text(ui_ctx, "<- change camera speed", hover_text, VAST_UI_COLOR_TEXT);
        }
    }

    /* Sun Speed */
    vast_sb_s8_pad(&sb, "Sun. Speed", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->sun_speed, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Sun Speed Slider */
    {
        vast_ui_result slider = vast_ui_slider(
            ui_ctx,
            881,
            vast_ui_rect_init(
                (f32)(col_1_w + 2) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                0.0f,
                (f32)(fw + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor * 3,
                ui_ctx->font_size * 0.5f),
            &state->sun_speed,
            0.0f,                      /* min */
            0.4f,                      /* max */
            0.0f,                      /* step (0.0f for continuous) */
            VAST_UI_COLOR_PANEL_LIGHT, /* track */
            VAST_UI_COLOR_TEXT_WARN,   /* fill */
            VAST_UI_COLOR_TEXT         /* thumb */
        );

        if (slider.state & VAST_UI_STATE_HOVER)
        {
            vast_ui_rect hover_text = slider.rect;
            hover_text.y -= ui_ctx->font_size * 0.5f * 0.5f;
            hover_text.x += slider.rect.w + ui_ctx->font_size;
            vast_ui_push_text(ui_ctx, "<- change sun speed", hover_text, VAST_UI_COLOR_TEXT);
        }
    }

    /* Sun Cycle */
    vast_sb_s8_pad(&sb, "Sun. Cycle", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->sun_cycle, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Sun Cycle Slider */
    {
        vast_ui_result slider = vast_ui_slider(
            ui_ctx,
            882,
            vast_ui_rect_init(
                (f32)(col_1_w + 2) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                0.0f,
                (f32)(fw + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor * 3,
                ui_ctx->font_size * 0.5f),
            &state->sun_cycle,
            -1.0f,                     /* min */
            1.0f,                      /* max */
            0.0f,                      /* step (0.0f for continuous) */
            VAST_UI_COLOR_PANEL_LIGHT, /* track */
            VAST_UI_COLOR_TEXT_WARN,   /* fill */
            VAST_UI_COLOR_TEXT         /* thumb */
        );

        if (slider.state & VAST_UI_STATE_HOVER)
        {
            vast_ui_rect hover_text = slider.rect;
            hover_text.y -= ui_ctx->font_size * 0.5f * 0.5f;
            hover_text.x += slider.rect.w + ui_ctx->font_size;
            vast_ui_push_text(ui_ctx, "<- change sun cycle", hover_text, VAST_UI_COLOR_TEXT);
        }
    }

    /* Wind Speed */
    vast_sb_s8_pad(&sb, "Wind Speed", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->wind_speed, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Wind Speed Slider */
    {
        vast_ui_result slider = vast_ui_slider(
            ui_ctx,
            404,
            vast_ui_rect_init(
                (f32)(col_1_w + 2) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                0.0f,
                (f32)(fw + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor * 3,
                ui_ctx->font_size * 0.5f),
            &state->wind_speed,
            0.0f,                      /* min */
            1000.0f,                   /* max */
            10.0f,                     /* step (0.0f for continuous) */
            VAST_UI_COLOR_PANEL_LIGHT, /* track */
            VAST_UI_COLOR_TEXT_WARN,   /* fill */
            VAST_UI_COLOR_TEXT         /* thumb */
        );

        if (slider.state & VAST_UI_STATE_HOVER)
        {
            vast_ui_rect hover_text = slider.rect;
            hover_text.y -= ui_ctx->font_size * 0.5f * 0.5f;
            hover_text.x += slider.rect.w + ui_ctx->font_size;
            vast_ui_push_text(ui_ctx, "<- change wind speed", hover_text, VAST_UI_COLOR_TEXT);
        }
    }

    /* Water Height */
    vast_sb_s8_pad(&sb, "Water Height", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->water_height, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Water Height Slider */
    {
        vast_ui_result slider = vast_ui_slider(
            ui_ctx,
            505,
            vast_ui_rect_init(
                (f32)(col_1_w + 2) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                0.0f,
                (f32)(fw + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor * 3,
                ui_ctx->font_size * 0.5f),
            &state->water_height,
            -10.0f,                    /* min */
            200.0f,                    /* max */
            0.5f,                      /* step (0.0f for continuous) */
            VAST_UI_COLOR_PANEL_LIGHT, /* track */
            VAST_UI_COLOR_TEXT_WARN,   /* fill */
            VAST_UI_COLOR_TEXT         /* thumb */
        );

        if (slider.state & VAST_UI_STATE_HOVER)
        {
            vast_ui_rect hover_text = slider.rect;
            hover_text.y -= ui_ctx->font_size * 0.5f * 0.5f;
            hover_text.x += slider.rect.w + ui_ctx->font_size;
            vast_ui_push_text(ui_ctx, "<- change water height", hover_text, VAST_UI_COLOR_TEXT);
        }
    }

    /* Cloud Height */
    vast_sb_s8_pad(&sb, "Cloud Height", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->cloud_height, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Cloud Height Slider */
    {
        vast_ui_result slider = vast_ui_slider(
            ui_ctx,
            606,
            vast_ui_rect_init(
                (f32)(col_1_w + 2) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                0.0f,
                (f32)(fw + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor * 3,
                ui_ctx->font_size * 0.5f),
            &state->cloud_height,
            10.0f,                     /* min */
            2000.0f,                   /* max */
            10.0f,                     /* step (0.0f for continuous) */
            VAST_UI_COLOR_PANEL_LIGHT, /* track */
            VAST_UI_COLOR_TEXT_WARN,   /* fill */
            VAST_UI_COLOR_TEXT         /* thumb */
        );

        if (slider.state & VAST_UI_STATE_HOVER)
        {
            vast_ui_rect hover_text = slider.rect;
            hover_text.y -= ui_ctx->font_size * 0.5f * 0.5f;
            hover_text.x += slider.rect.w + ui_ctx->font_size;
            vast_ui_push_text(ui_ctx, "<- change cloud height", hover_text, VAST_UI_COLOR_TEXT);
        }
    }

    /* Fog Start */
    vast_sb_s8_pad(&sb, "Fog Start", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->fog_start, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Fog Start Slider */
    {
        vast_ui_result slider = vast_ui_slider(
            ui_ctx,
            991,
            vast_ui_rect_init(
                (f32)(col_1_w + 2) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                0.0f,
                (f32)(fw + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor * 3,
                ui_ctx->font_size * 0.5f),
            &state->fog_start,
            64.0f,                     /* min */
            8192.0f,                   /* max */
            64.0f,                     /* step (0.0f for continuous) */
            VAST_UI_COLOR_PANEL_LIGHT, /* track */
            VAST_UI_COLOR_TEXT_WARN,   /* fill */
            VAST_UI_COLOR_TEXT         /* thumb */
        );

        if (slider.state & VAST_UI_STATE_HOVER)
        {
            vast_ui_rect hover_text = slider.rect;
            hover_text.y -= ui_ctx->font_size * 0.5f * 0.5f;
            hover_text.x += slider.rect.w + ui_ctx->font_size;
            vast_ui_push_text(ui_ctx, "<- change fog start", hover_text, VAST_UI_COLOR_TEXT);
        }
    }

    /* Fog End */
    vast_sb_s8_pad(&sb, "Fog End", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->fog_end, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Fog End Slider */
    {
        vast_ui_result slider = vast_ui_slider(
            ui_ctx,
            992,
            vast_ui_rect_init(
                (f32)(col_1_w + 2) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                0.0f,
                (f32)(fw + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor * 3,
                ui_ctx->font_size * 0.5f),
            &state->fog_end,
            128.0f,                    /* min */
            8192.0f,                   /* max */
            64.0f,                     /* step (0.0f for continuous) */
            VAST_UI_COLOR_PANEL_LIGHT, /* track */
            VAST_UI_COLOR_TEXT_WARN,   /* fill */
            VAST_UI_COLOR_TEXT         /* thumb */
        );

        if (slider.state & VAST_UI_STATE_HOVER)
        {
            vast_ui_rect hover_text = slider.rect;
            hover_text.y -= ui_ctx->font_size * 0.5f * 0.5f;
            hover_text.x += slider.rect.w + ui_ctx->font_size;
            vast_ui_push_text(ui_ctx, "<- change fog end", hover_text, VAST_UI_COLOR_TEXT);
        }
    }

    (void)platform_state;

    vast_ui_panel_end(ui_ctx);
}

VAST_API void vast_ui_window_profiler(vast_platform_state *platform_state, vast_state *state, vast_ui_context *ui_ctx)
{
    f32 prof_win_w = 548.0f;
    f32 prof_win_h = 280.0f;
    f32 prof_win_x = (f32)platform_state->window.width - prof_win_w;
    f32 prof_win_y = 0.0f;

    vast_ui_result prof_panel = vast_ui_panel_begin(ui_ctx, vast_ui_rect_init(prof_win_x, prof_win_y, prof_win_w, prof_win_h));

    vast_ui_push_rect(ui_ctx, prof_panel, VAST_UI_COLOR_PANEL);
    vast_ui_push_text(ui_ctx, "Profiler Metrics (milliseconds)", prof_panel.rect, VAST_UI_COLOR_TEXT);

    (void)state;

    /* Space past header */
    ui_ctx->cursor_y += ui_ctx->font_size;

    if (vast_profiler_entries_count > 0)
    {
        u32 i;

        for (i = 0; i < vast_profiler_entries_count; ++i)
        {
            vast_profiler_entry entry = vast_profiler_entries[i];
            static s8 prof_buf[256];
            vast_sb sb = {0};
            sb.buffer = prof_buf;
            sb.size = sizeof(prof_buf);
            sb.length = 0;

            if (i == 0)
            {
                vast_sb_s8_pad(&sb, "Name", 22, ' ', VAST_SB_PAD_RIGHT);
                vast_sb_s8_pad(&sb, "last", 9, ' ', VAST_SB_PAD_LEFT);
                vast_sb_s8_pad(&sb, "min", 8, ' ', VAST_SB_PAD_LEFT);
                vast_sb_s8_pad(&sb, "max", 8, ' ', VAST_SB_PAD_LEFT);
                vast_sb_s8_pad(&sb, "avg", 8, ' ', VAST_SB_PAD_LEFT);
                vast_sb_s8_pad(&sb, "cnt", 6, ' ', VAST_SB_PAD_LEFT);
                vast_ui_label(ui_ctx, prof_buf, VAST_UI_COLOR_TEXT_LIGHT);
                sb.length = 0;
            }

            vast_sb_s8_pad(&sb, entry.name, 22, ' ', VAST_SB_PAD_RIGHT);
            vast_sb_f64_pad(&sb, entry.time_ms_last, 4, 9, ' ', VAST_SB_PAD_LEFT);
            vast_sb_f64_pad(&sb, entry.time_ms_min, 3, 8, ' ', VAST_SB_PAD_LEFT);
            vast_sb_f64_pad(&sb, entry.time_ms_max, 3, 8, ' ', VAST_SB_PAD_LEFT);
            vast_sb_f64_pad(&sb, entry.counter > 0 ? (entry.time_ms_total / (f64)entry.counter) : 0.0, 3, 8, ' ', VAST_SB_PAD_LEFT);
            vast_sb_i32_pad(&sb, (i32)entry.counter, 6, ' ', VAST_SB_PAD_LEFT);
            vast_ui_label(ui_ctx, prof_buf, entry.time_ms_last < 0.1 ? VAST_UI_COLOR_TEXT : entry.time_ms_last < 1.0 ? VAST_UI_COLOR_TEXT_WARN
                                                                                                                     : VAST_UI_COLOR_TEXT_ERROR);
        }
    }
    else
    {
        vast_ui_label(ui_ctx, "No profiler entries found.", VAST_UI_COLOR_TEXT);
    }

    vast_ui_panel_end(ui_ctx);
}

VAST_API void vast_ui_window_rendering(vast_platform_state *platform_state, vast_state *state, vast_ui_context *ui_ctx)
{
    static s8 buffer[128];
    vast_sb sb = {0};

    f32 panel_x = 0.0f;
    f32 panel_y = 0.0f;
    f32 panel_w = 250.0f;
    f32 panel_h = 510.0f;

    u32 col_1_w = 16;
    i32 fdec = 4;
    u32 fw = 9;

    vast_ui_result panel = vast_ui_panel_begin(ui_ctx, vast_ui_rect_init(panel_x, panel_y, panel_w, panel_h));
    vast_ui_push_rect(ui_ctx, panel, VAST_UI_COLOR_PANEL);

    (void)platform_state;
    (void)state;

    sb.buffer = buffer;
    sb.size = sizeof(buffer);
    sb.length = 0;

    /* Renderer */
    {
        s8 *renderer = &*platform_state->graphics.opengl.gl_renderer;

        vast_ui_limit_s8(renderer, 27);
        vast_sb_s8(&sb, renderer);
        vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT_LIGHT);
        sb.length = 0;
    }

    /* Spacer */
    ui_ctx->cursor_y += (ui_ctx->font_size * 0.5f);

    /* FPS */
    vast_sb_s8_pad(&sb, "FPS", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)platform_state->timing.frame_rate, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* FPS Target */
    vast_sb_s8_pad(&sb, "FPS Target", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)platform_state->timing.frame_rate_target, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* FPS Targt Slider */
    {
        f32 fps_target = (f32)platform_state->timing.frame_rate_target;

        vast_ui_result slider = vast_ui_slider(
            ui_ctx,
            101,
            vast_ui_rect_init(
                (f32)(col_1_w + 2) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                0.0f,
                (f32)(fw + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                ui_ctx->font_size * 0.5f),
            &fps_target,
            0.0f,                      /* min */
            240.0f,                    /* max */
            10.0f,                     /* step (0.0f for continuous) */
            VAST_UI_COLOR_PANEL_LIGHT, /* track */
            VAST_UI_COLOR_TEXT_WARN,   /* fill */
            VAST_UI_COLOR_TEXT         /* thumb */
        );

        if (slider.state & VAST_UI_STATE_HOVER)
        {
            vast_ui_rect hover_text = slider.rect;
            hover_text.y -= ui_ctx->font_size * 0.5f * 0.5f;
            hover_text.x += slider.rect.w + ui_ctx->font_size;
            vast_ui_push_text(ui_ctx, "<- move to zero for unlimited FPS", hover_text, VAST_UI_COLOR_TEXT);
        }

        platform_state->timing.frame_rate_target = (u32)fps_target;
    }

    /* Delta Time */
    vast_sb_s8_pad(&sb, "Delta", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)platform_state->timing.time_delta, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Time Elapsed */
    vast_sb_s8_pad(&sb, "Time", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)platform_state->timing.time_elapsed, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Window Width */
    vast_sb_s8_pad(&sb, "Win. Width", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_i32_pad(&sb, (i32)platform_state->window.width, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Window Height */
    vast_sb_s8_pad(&sb, "Win. Height", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_i32_pad(&sb, (i32)platform_state->window.height, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Culled Objects */
    vast_sb_s8_pad(&sb, "Culled", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_i32_pad(&sb, (i32)state->rendering_objects_culled, 4, ' ', VAST_SB_PAD_LEFT);
    vast_sb_s8(&sb, "/");
    vast_sb_i32_pad(&sb, (i32)state->rendering_objects_culled_count, 4, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Occluded Objects */
    vast_sb_s8_pad(&sb, "Occluded", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_i32_pad(&sb, (i32)state->rendering_objects_occluded, 4, ' ', VAST_SB_PAD_LEFT);
    vast_sb_s8(&sb, "/");
    vast_sb_i32_pad(&sb, (i32)state->rendering_objects_occluded_count, 4, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Vertices */
    vast_sb_s8_pad(&sb, "Vertices", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_i32_pad(&sb, (i32)state->rendering_vertices_count, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Indices */
    vast_sb_s8_pad(&sb, "Indices", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_i32_pad(&sb, (i32)state->rendering_indices_count, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Near Plane */
    vast_sb_s8_pad(&sb, "Near Plane", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->projection_plane_near, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Near Plane Slider */
    {
        vast_ui_slider(
            ui_ctx,
            6565,
            vast_ui_rect_init(
                (f32)(col_1_w + 2) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                0.0f,
                (f32)(fw + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                ui_ctx->font_size * 0.5f),
            &state->projection_plane_near,
            0.1f,                      /* min */
            10.0f,                     /* max */
            0.1f,                      /* step (0.0f for continuous) */
            VAST_UI_COLOR_PANEL_LIGHT, /* track */
            VAST_UI_COLOR_TEXT_WARN,   /* fill */
            VAST_UI_COLOR_TEXT         /* thumb */
        );
    }

    /* Far Plane */
    vast_sb_s8_pad(&sb, "Far Plane", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->projection_plane_far, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* Far Plane Slider */
    {
        vast_ui_slider(
            ui_ctx,
            6566,
            vast_ui_rect_init(
                (f32)(col_1_w + 2) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                0.0f,
                (f32)(fw + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor,
                ui_ctx->font_size * 0.5f),
            &state->projection_plane_far,
            256.0f,                    /* min */
            8192.0f,                   /* max */
            256.0f,                    /* step (0.0f for continuous) */
            VAST_UI_COLOR_PANEL_LIGHT, /* track */
            VAST_UI_COLOR_TEXT_WARN,   /* fill */
            VAST_UI_COLOR_TEXT         /* thumb */
        );
    }

    /* Spacer */
    ui_ctx->cursor_y += (ui_ctx->font_size * 0.5f);

    /* Draw Calls */
    vast_sb_s8_pad(&sb, "Toggle", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, "  ");
    vast_sb_s8_pad(&sb, "Draws", fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT_LIGHT);
    sb.length = 0;

    vast_ui_button_render_toogle(platform_state, state, ui_ctx, 2, "Terrain", &state->rendering_enabled_terrain, state->rendering_draw_calls_terrain, (f32)col_1_w, fw);
    vast_ui_button_render_toogle(platform_state, state, ui_ctx, 3, "Water", &state->rendering_enabled_water, state->rendering_draw_calls_water, (f32)col_1_w, fw);
    vast_ui_button_render_toogle(platform_state, state, ui_ctx, 4, "Sky", &state->rendering_enabled_sky, state->rendering_draw_calls_sky, (f32)col_1_w, fw);
    vast_ui_button_render_toogle(platform_state, state, ui_ctx, 5, "Post", &state->rendering_enabled_post, state->rendering_draw_calls_post, (f32)col_1_w, fw);
    vast_ui_button_render_toogle(platform_state, state, ui_ctx, 14, "Debug Cam.", &state->rendering_enabled_debug_camera, 0, (f32)col_1_w, fw);
    vast_ui_button_render_toogle(platform_state, state, ui_ctx, 6, "Wireframe", &state->rendering_enabled_wireframe, 0, (f32)col_1_w, fw);

    if (platform_state->graphics.vsync_available)
    {
        u8 vsync_before = platform_state->graphics.vsync_enabled;

        vast_ui_button_render_toogle(platform_state, state, ui_ctx, 7, "VSync", &platform_state->graphics.vsync_enabled, 0, (f32)col_1_w, fw);

        if (platform_state->graphics.vsync_enabled != vsync_before)
        {
            platform_state->graphics.vsync_changed = 1;
        }
    }

    /* Spacer */
    ui_ctx->cursor_y += (ui_ctx->font_size * 0.5f);

    vast_sb_s8(&sb, "Memory Information (MB)");
    vast_ui_label(ui_ctx, buffer, VAST_UI_COLOR_TEXT_LIGHT);
    sb.length = 0;

    /* CPU Perm Total */
    vast_sb_s8_pad(&sb, "CPU Perm.  Total", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->memory_region_permanent.size / 1024.0 / 1024.0, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* CPU Perm Used */
    vast_sb_s8_pad(&sb, "CPU Perm.    Use", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->memory_region_permanent.offset / 1024.0 / 1024.0, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, state->memory_region_permanent.offset > 1024 * 1024 * 1 ? VAST_UI_COLOR_TEXT_WARN : VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* CPU Trans Total */
    vast_sb_s8_pad(&sb, "CPU Trans. Total", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->memory_region_transient.size / 1024.0 / 1024.0, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* CPU Trans Used */
    vast_sb_s8_pad(&sb, "CPU Trans.   Use", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->memory_region_transient.offset / 1024.0 / 1024.0, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, state->memory_region_transient.offset > 1024 * 1024 * 1 ? VAST_UI_COLOR_TEXT_WARN : VAST_UI_COLOR_TEXT);
    sb.length = 0;

    /* GPU VRAM Used */
    vast_sb_s8_pad(&sb, "GPU VRAM Tex Use", col_1_w, ' ', VAST_SB_PAD_RIGHT);
    vast_sb_s8(&sb, ": ");
    vast_sb_f64_pad(&sb, (f64)state->memory_vram_texture_usage / 1024.0 / 1024.0, fdec, fw, ' ', VAST_SB_PAD_LEFT);
    vast_ui_label(ui_ctx, sb.buffer, VAST_UI_COLOR_TEXT);
    sb.length = 0;

    vast_ui_panel_end(ui_ctx);
}

VAST_API void vast_ui_window_toolbar(vast_platform_state *platform_state, vast_state *state, vast_ui_context *ui_ctx)
{
    f32 toolbar_x = 0;
    f32 toolbar_y = (f32)platform_state->window.height - ui_ctx->font_size;
    f32 toolbar_width = (f32)platform_state->window.width;
    f32 toolbar_height = ui_ctx->font_size;
    f32 padding_last = ui_ctx->padding;

    vast_ui_rect last_rect = {0};

    vast_ui_result toolbar = {0};
    toolbar.rect = vast_ui_rect_init(toolbar_x, toolbar_y, toolbar_width, toolbar_height);

    ui_ctx->padding = 0.0f;

    vast_ui_push_rect(ui_ctx, toolbar, VAST_UI_COLOR_PANEL);

    {
        static s8 buffer[64];

        vast_sb sb = {0};
        sb.buffer = buffer;
        sb.size = sizeof(buffer);
        sb.length = 0;

        vast_sb_i32_pad(&sb, (i32)platform_state->timing.frame_rate, 4, ' ', VAST_SB_PAD_LEFT);
        vast_sb_s8(&sb, " FPS");

        /* FPS/Rendering Panel button */
        {
            vast_ui_result btn = vast_ui_button(ui_ctx, 99, vast_ui_rect_init(0, (f32)platform_state->window.height - ui_ctx->font_size, (f32)(sb.length + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor, ui_ctx->font_size));

            u32 btn_color;

            last_rect = btn.rect;

            if (state->ui_panel_enabled_rendering)
            {
                btn_color = VAST_UI_COLOR_ACTIVE;
            }
            else
            {
                f32 pulse = 0.5f + 0.5f * vast_sinf((f32)platform_state->timing.time_elapsed * 2.5f);
                btn_color = vast_ui_color_lerp(0xFF444444, 0xFF666666, pulse);
            }

            if (btn.state & VAST_UI_STATE_HOVER)
            {
                vast_ui_rect hover_text = btn.rect;
                hover_text.y -= ui_ctx->font_size;
                vast_ui_push_text(ui_ctx, "(1) click to show/hide rendering panel", hover_text, VAST_UI_COLOR_TEXT);

                btn_color = vast_ui_color_darken(btn_color, 0.8f);
            }

            if (btn.state & VAST_UI_STATE_PRESSED)
            {
                state->ui_panel_enabled_rendering = !state->ui_panel_enabled_rendering;
            }

            vast_ui_push_rect(ui_ctx, btn, btn_color);
            vast_ui_push_text(ui_ctx, sb.buffer, btn.rect, VAST_UI_COLOR_TEXT);

            sb.length = 0;
        }

        vast_sb_s8(&sb, " Profiler");

        /* Profiler Panel button */
        {
            vast_ui_result btn = vast_ui_button(ui_ctx, 202, vast_ui_rect_init(last_rect.x + last_rect.w, (f32)platform_state->window.height - ui_ctx->font_size, (f32)(sb.length + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor, ui_ctx->font_size));

            u32 btn_color;

            last_rect = btn.rect;

            if (state->ui_panel_enabled_profiler)
            {
                btn_color = VAST_UI_COLOR_ACTIVE;
            }
            else
            {
                f32 pulse = 0.5f + 0.5f * vast_sinf((f32)platform_state->timing.time_elapsed * 2.5f);
                btn_color = vast_ui_color_lerp(0xFF7A3B1E, 0xFFB86B2B, pulse);
            }

            if (btn.state & VAST_UI_STATE_HOVER)
            {
                vast_ui_rect hover_text = btn.rect;
                hover_text.y -= ui_ctx->font_size;
                vast_ui_push_text(ui_ctx, "(2) click to show/hide profiler panel", hover_text, VAST_UI_COLOR_TEXT);

                btn_color = vast_ui_color_darken(btn_color, 0.8f);
            }

            if (btn.state & VAST_UI_STATE_PRESSED)
            {
                state->ui_panel_enabled_profiler = !state->ui_panel_enabled_profiler;
            }

            vast_ui_push_rect(ui_ctx, btn, btn_color);
            vast_ui_push_text(ui_ctx, sb.buffer, btn.rect, VAST_UI_COLOR_TEXT);

            sb.length = 0;
        }

        vast_sb_f64_pad(&sb, (f64)state->camera.position.x, 2, 7, ' ', VAST_SB_PAD_LEFT);
        vast_sb_s8(&sb, "|");
        vast_sb_f64_pad(&sb, (f64)state->camera.position.y, 2, 7, ' ', VAST_SB_PAD_LEFT);
        vast_sb_s8(&sb, "|");
        vast_sb_f64_pad(&sb, (f64)state->camera.position.z, 2, 7, ' ', VAST_SB_PAD_LEFT);

        /* World Panel button */
        {
            vast_ui_result btn = vast_ui_button(ui_ctx, 999, vast_ui_rect_init(last_rect.x + last_rect.w, (f32)platform_state->window.height - ui_ctx->font_size, (f32)(sb.length + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor, ui_ctx->font_size));

            u32 btn_color;

            last_rect = btn.rect;

            if (state->ui_panel_enabled_world)
            {
                btn_color = VAST_UI_COLOR_ACTIVE;
            }
            else
            {
                f32 pulse = 0.5f + 0.5f * vast_sinf((f32)platform_state->timing.time_elapsed * 2.5f);
                btn_color = vast_ui_color_lerp(0xFF4A1832u, 0xFF6E244Cu, pulse);
            }

            if (btn.state & VAST_UI_STATE_HOVER)
            {
                vast_ui_rect hover_text = btn.rect;
                hover_text.y -= ui_ctx->font_size;
                vast_ui_push_text(ui_ctx, "(3) click to show/hide world panel", hover_text, VAST_UI_COLOR_TEXT);

                btn_color = vast_ui_color_darken(btn_color, 0.8f);
            }

            if (btn.state & VAST_UI_STATE_PRESSED)
            {
                state->ui_panel_enabled_world = !state->ui_panel_enabled_world;
            }

            vast_ui_push_rect(ui_ctx, btn, btn_color);
            vast_ui_push_text(ui_ctx, sb.buffer, btn.rect, VAST_UI_COLOR_TEXT);
            sb.length = 0;
        }

        /* Info Text */
        {
            vast_ui_rect info_text_rect = vast_ui_rect_init(last_rect.x + last_rect.w, (f32)platform_state->window.height - ui_ctx->font_size, (f32)(sb.length + 1) * ui_ctx->font_size * ui_ctx->font_advance_factor, ui_ctx->font_size);

            last_rect = info_text_rect;

            vast_ui_push_text(ui_ctx, " <- Click one of the buttons to show/hide info", info_text_rect, VAST_UI_COLOR_TEXT_LIGHT);
            sb.length = 0;
        }
    }

    (void)state;

    ui_ctx->padding = padding_last;
}

/* #############################################################################
 * # [SECTION] UI Renderer
 * #############################################################################
 */
VAST_API void vast_ui_shader_load(vast_platform_state *platform_state, vast_state *state)
{
    vast_opengl_api *gl = &platform_state->graphics.opengl;

    vast_asset asset_vertex = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_VERT_UI);
    vast_asset asset_fragment = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_FRAG_UI);

    VAST_ASSERT(asset_vertex.data);
    VAST_ASSERT(asset_fragment.data);

    if (opengl_shader_load(platform_state, &state->ui_shader.header, (s8 *)asset_vertex.data, asset_vertex.size, (s8 *)asset_fragment.data, asset_fragment.size))
    {
        state->ui_shader.loc_iResolution = gl->glGetUniformLocation(state->ui_shader.header.program, "iResolution");
        state->ui_shader.loc_iTime = gl->glGetUniformLocation(state->ui_shader.header.program, "iTime");
        state->ui_shader.loc_texture_font = gl->glGetUniformLocation(state->ui_shader.header.program, "tex_font");
    }
    else
    {
        platform_state->api.io_print("Cannot compile font shaders!\n");
    }
}

VAST_API void vast_ui_render(vast_platform_state *platform_state, vast_state *state)
{
    static u8 ui_initialized = 0;

    static vast_ui_context ui_ctx = {0};
    static u32 ui_vao = 0;
    static u32 ui_vbo = 0;

    vast_opengl_api *gl = &platform_state->graphics.opengl;

    if (!ui_initialized)
    {
        vast_asset asset_font = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_FONT);

#define INSTANCE_DATA_COUNT 2048
        static vast_ui_instance_data instance_data[INSTANCE_DATA_COUNT];

        /* Load Shader */
        vast_ui_shader_load(platform_state, state);

        /* Setup ui context */
        ui_ctx.instances = instance_data;
        ui_ctx.instances_count = 0;
        ui_ctx.instances_size = INSTANCE_DATA_COUNT;

        /* Load Font Texture */
        gl->glGenTextures(1, &state->ui_font_texture_id);
        gl->glBindTexture(GL_TEXTURE_2D, state->ui_font_texture_id);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 2);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        gl->glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        gl->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, (i32)state->ui_font_texture_width, (i32)state->ui_font_texture_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, asset_font.data);
        gl->glGenerateMipmap(GL_TEXTURE_2D);
        gl->glActiveTexture(GL_TEXTURE0);

        /* Setup Instanced VAO + VBO */
        gl->glGenVertexArrays(1, &ui_vao);
        gl->glBindVertexArray(ui_vao);

        gl->glGenBuffers(1, &ui_vbo);
        gl->glBindBuffer(GL_ARRAY_BUFFER, ui_vbo);
        gl->glBufferData(GL_ARRAY_BUFFER, sizeof(instance_data), 0, GL_DYNAMIC_DRAW);

        /* location 0: a_rect (pos_x, pos_y, size_x, size_y) */
        gl->glEnableVertexAttribArray(0);
        gl->glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(vast_ui_instance_data), (void *)0);
        gl->glVertexAttribDivisor(0, 1);

        /* location 1: a_color */
        gl->glEnableVertexAttribArray(1);
        gl->glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(vast_ui_instance_data), (void *)(4 * sizeof(f32)));
        gl->glVertexAttribDivisor(1, 1);

        /* location 2: a_glyph_index */
        gl->glEnableVertexAttribArray(2);
        gl->glVertexAttribIPointer(2, 1, GL_UNSIGNED_INT, sizeof(vast_ui_instance_data), (void *)(4 * sizeof(f32) + sizeof(u32)));
        gl->glVertexAttribDivisor(2, 1);

        gl->glBindBuffer(GL_ARRAY_BUFFER, 0);
        gl->glBindVertexArray(0);

        ui_initialized = 1;
    }

    /* Check Key Presses */
    {
        vast_platform_input_keyboard *keyboard = &platform_state->input.keyboard;

        if (keyboard->keys_is_down[VAST_KEYBOARD_KEY_1] && !keyboard->keys_was_down[VAST_KEYBOARD_KEY_1])
        {
            state->ui_panel_enabled_rendering = !state->ui_panel_enabled_rendering;
        }

        if (keyboard->keys_is_down[VAST_KEYBOARD_KEY_2] && !keyboard->keys_was_down[VAST_KEYBOARD_KEY_2])
        {
            state->ui_panel_enabled_profiler = !state->ui_panel_enabled_profiler;
        }

        if (keyboard->keys_is_down[VAST_KEYBOARD_KEY_3] && !keyboard->keys_was_down[VAST_KEYBOARD_KEY_3])
        {
            state->ui_panel_enabled_world = !state->ui_panel_enabled_world;
        }
    }

    /* Update */
    {
        vast_ui_begin(
            &ui_ctx,
            platform_state->window.width, platform_state->window.height,
            (f32)platform_state->input.mouse.x,
            (f32)platform_state->window.height - (f32)platform_state->input.mouse.y,
            platform_state->input.mouse.keys_is_down[VAST_MOUSE_KEY_LEFT],
            state->ui_scale, state->ui_padding,
            state->ui_font_size, state->ui_font_advancement_factor);

        (void)vast_ui_window_tile;

        if (state->ui_panel_enabled_world)
        {
            vast_ui_window_world(platform_state, state, &ui_ctx);
        }

        if (state->ui_panel_enabled_profiler)
        {
            vast_ui_window_profiler(platform_state, state, &ui_ctx);
        }

        if (state->ui_panel_enabled_rendering)
        {
            vast_ui_window_rendering(platform_state, state, &ui_ctx);
        }

        vast_ui_window_toolbar(platform_state, state, &ui_ctx);

        vast_ui_end(&ui_ctx);
    }

    if (ui_ctx.instances_count == 0)
    {
        return;
    }

    /* Render */
    VAST_PROFILER_BEGIN(font_render);
    {
        gl->glDisable(GL_DEPTH_TEST);
        gl->glEnable(GL_BLEND);
        gl->glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        gl->glUseProgram(state->ui_shader.header.program);
        gl->glActiveTexture(GL_TEXTURE0);
        gl->glBindTexture(GL_TEXTURE_2D, state->ui_font_texture_id);

        gl->glUniform3f(state->ui_shader.loc_iResolution, (f32)platform_state->window.width, (f32)platform_state->window.height, 1.0f);
        gl->glUniform1f(state->ui_shader.loc_iTime, (f32)platform_state->timing.time_elapsed);
        gl->glUniform1i(state->ui_shader.loc_texture_font, 0);

        gl->glBindBuffer(GL_ARRAY_BUFFER, ui_vbo);
        gl->glBufferSubData(GL_ARRAY_BUFFER, 0, (i32)ui_ctx.instances_count * (i32)sizeof(vast_ui_instance_data), ui_ctx.instances);
        gl->glBindBuffer(GL_ARRAY_BUFFER, 0);

        gl->glBindVertexArray(ui_vao);
        gl->glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, ui_ctx.instances_count);
        gl->glBindVertexArray(0);

        gl->glDisable(GL_BLEND);
        gl->glEnable(GL_DEPTH_TEST);

        state->rendering_draw_calls_ui++;
    }
    VAST_PROFILER_END(font_render);
}

#endif /* VAST_RENDERER_UI_H */