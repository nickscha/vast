#ifndef VAST_STATE_H
#define VAST_STATE_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h"               /* Basic types (u8, u32, ...) */
#include "vast.h"                     /* Platform memory struct     */
#include "vast_math_linear_algebra.h" /* Vectors/Matrices           */
#include "vast_camera.h"              /* Camera data                */
#include "vast_tiles.h"               /* Toroidal Tile data         */

/* #############################################################################
 * # [SECTION] Shader Structs
 * #############################################################################
 */
typedef struct vast_shader_header
{
    u32 created;
    u32 program;
    u8 had_failure;

} vast_shader_header;

typedef struct vast_shader_noisemap
{
    vast_shader_header header;

} vast_shader_noisemap;

typedef struct vast_shader_tile_heightmap
{
    vast_shader_header header;

    i32 loc_tile_offset;
    i32 loc_tile_size;
    i32 loc_texture_size;
    i32 loc_stamp_map;
    i32 loc_stamp_core_size;
    i32 loc_stamp_available;

} vast_shader_tile_heightmap;

typedef struct vast_shader_tile_heightmap_minmax
{
    vast_shader_header header;

    i32 loc_heightmap;
    i32 loc_layer;
    i32 loc_tex_size;

} vast_shader_tile_heightmap_minmax;

typedef struct vast_shader_tile_normalmap
{
    vast_shader_header header;

    i32 loc_tile_offset;
    i32 loc_tile_size;
    i32 loc_texture_size;
    i32 loc_stamp_map;
    i32 loc_stamp_core_size;
    i32 loc_stamp_available;

} vast_shader_tile_normalmap;

typedef struct vast_shader_tile_final
{
    vast_shader_header header;

    i32 loc_tile_offset;
    i32 loc_view_projection;
    i32 loc_is_dirty;
    i32 loc_heightmap;
    i32 loc_normalmap;
    i32 loc_noisemap;
    i32 loc_texture_array_layer;
    i32 loc_iResolution;
    i32 loc_iTime;
    i32 loc_iMouse;
    i32 loc_camera;
    i32 loc_sun_dir;
    i32 loc_camera_view_dir;
    i32 loc_tile_size;
    i32 loc_grid_res;
    i32 loc_visualization_mode;
    i32 loc_wind_data;
    i32 loc_cloud_height;
    i32 loc_water_height;
    i32 loc_fog_start;
    i32 loc_fog_end;

} vast_shader_tile_final;

typedef struct vast_shader_water
{
    vast_shader_header header;

    i32 loc_tile_offset;
    i32 loc_view_projection;
    i32 loc_heightmap;
    i32 loc_normalmap;
    i32 loc_noisemap;
    i32 loc_texture_array_layer;
    i32 loc_water_level;
    i32 loc_tile_size;
    i32 loc_grid_res;
    i32 loc_iTime;
    i32 loc_sun_dir;
    i32 loc_camera;
    i32 loc_texture_size;
    i32 loc_lod;
    i32 loc_wind_data;
    i32 loc_cloud_height;
    i32 loc_fog_start;
    i32 loc_fog_end;

} vast_shader_water;

typedef struct vast_shader_sky
{
    vast_shader_header header;

    i32 loc_iResolution;
    i32 loc_iTime;
    i32 loc_camera;
    i32 loc_camera_basis;
    i32 loc_sun_dir;
    i32 loc_noisemap;
    i32 loc_wind_data;
    i32 loc_cloud_height;

} vast_shader_sky;

typedef struct vast_shader_post_processing
{
    vast_shader_header header;

    i32 loc_scene_texture;
    i32 loc_iResolution;
    i32 loc_iTime;
    i32 loc_sunScreenPos;

} vast_shader_post_processing;

typedef struct vast_shader_ui
{
    vast_shader_header header;

    i32 loc_iResolution;
    i32 loc_iTime;
    i32 loc_texture_font;

} vast_shader_ui;

/* #############################################################################
 * # [SECTION] State Single source of truth
 * #############################################################################
 */
typedef struct vast_state
{
    /* Memory Regions */
    vast_platform_memory memory_region_permanent;
    vast_platform_memory memory_region_transient;

    /* VRam Usage */
    u32 memory_vram_texture_usage;

    /* Rendering Toggle Flags */
    u8 rendering_enabled_terrain;
    u8 rendering_enabled_water;
    u8 rendering_enabled_sky;
    u8 rendering_enabled_post;
    u8 rendering_enabled_ui;
    u8 rendering_enabled_wireframe;
    u8 rendering_enabled_debug_camera;

    /* Rendering Draw Calls */
    u32 rendering_draw_calls_terrain;
    u32 rendering_draw_calls_water;
    u32 rendering_draw_calls_sky;
    u32 rendering_draw_calls_post;
    u32 rendering_draw_calls_ui;

    /* Rendering Culling/Occlusion/Vertices/Indices */
    u32 rendering_objects_culled;
    u32 rendering_objects_culled_count;
    u32 rendering_objects_occluded;
    u32 rendering_objects_occluded_count;
    u32 rendering_vertices_count;
    u32 rendering_indices_count;

    /* Shaders */
    vast_shader_noisemap noisemap_shader;
    vast_shader_tile_heightmap tiles_hm_shader;
    vast_shader_tile_heightmap_minmax tile_hm_minmax_shader;
    vast_shader_tile_normalmap tiles_nm_shader;
    vast_shader_tile_final tiles_shader;
    vast_shader_water water_shader;
    vast_shader_sky sky_shader;
    vast_shader_post_processing post_processing_shader;
    vast_shader_ui ui_shader;

    /* Camera */
    vast_camera camera;
    vast_camera camera_debug;
    f32 camera_speed;
    f32 camera_tile_backface_factor;

    /* Mouse */
    f32 mouse_sensitivity;

    /* View and Frustum data */
    f32 projection_plane_near;
    f32 projection_plane_far;
    vast_mat4x4 projection;
    vast_mat4x4 view;
    vast_mat4x4 view_projection;
    vast_mat4x4 view_projection_debug;
    vast_frustum view_frustum;

    /* Ligthing and Environmental data */
    f32 sun_speed;
    f32 sun_cycle;
    vast_vec3 sun_direction;
    vast_vec2 sun_screen_position;
    vast_vec3 wind_direction;
    f32 wind_speed;
    f32 water_height;
    f32 cloud_height;
    f32 fog_start;
    f32 fog_end;

    /* Post processing fields */
    u32 post_framebuffer_object_id;

    /* UI information */
    f32 ui_scale;   /* Default 1.0f */
    f32 ui_padding; /* Default 8.0f */
    u32 ui_font_texture_id;
    u32 ui_font_texture_width;
    u32 ui_font_texture_height;
    f32 ui_font_size;               /* Default 16.0f */
    f32 ui_font_advancement_factor; /* Default 0.55f */
    u8 ui_panel_enabled_rendering;
    u8 ui_panel_enabled_profiler;
    u8 ui_panel_enabled_world;

    /* Noisemap Data */
    u32 texture_id_noisemap;
    i32 resolution_base_noisemap;

    /* Tile data */
    vast_tiles tiles;
    u32 tile_visualization_mode;
    i32 resolution_base_stampmap;
    i32 resolution_base_heightmap;
    i32 resolution_base_normalmap;
    f32 tile_world_size;
    u32 texture_id_tile_heightmap_minmax;

    /* Stamp data*/
    u32 stamp_texture_id;
    i32 stamp_core_size;
    i32 stamp_texture_size;
    i32 stamp_gutter;
    u32 stamp_buf_bytes;
    f32 *stamp_buf;
    f32 stamp_strength;

} vast_state;

/* #############################################################################
 * # [SECTION] Vast State defaults
 * #############################################################################
 */
VAST_API VAST_INLINE void vast_state_initialize(vast_state *state)
{
    /* Rendering flags */
    state->rendering_enabled_terrain = 1;
    state->rendering_enabled_water = 1;
    state->rendering_enabled_sky = 1;
    state->rendering_enabled_post = 1;
    state->rendering_enabled_ui = 1;
    state->rendering_enabled_wireframe = 0;

    /* Camera */
    state->camera = vast_camera_init();
    state->camera.position.x = 0.0f;
    state->camera.position.y = 250.0f;
    state->camera.position.z = 0.0f;
    state->camera_speed = 100.0f;
    state->camera_debug = state->camera;

    /* Mouse */
    state->mouse_sensitivity = 0.1f;

    /* UI */
    state->ui_scale = 1.0f;
    state->ui_padding = 1.0f;
    state->ui_font_texture_width = 1024;
    state->ui_font_texture_height = 1024;
    state->ui_font_size = 16.0f;
    state->ui_font_advancement_factor = 0.55f;
    state->ui_panel_enabled_rendering = 1;
    state->ui_panel_enabled_profiler = 0;
    state->ui_panel_enabled_world = 0;

    /* Tiling */
    state->tile_world_size = 256.0f;
    state->tile_visualization_mode = 0;
    state->resolution_base_noisemap = 512;
    state->resolution_base_stampmap = 64;
    state->resolution_base_heightmap = 64;
    state->resolution_base_normalmap = 512;

    /* Projection/View */
    state->projection_plane_near = 1.0f;
    state->projection_plane_far = ((VAST_TILES_PER_SIDE - 1) / 2 + 1) * state->tile_world_size;

    /* Environmental */
    state->sun_cycle = 0.0f;
    state->sun_speed = 0.01f;
    state->wind_direction = vast_vec3_init(1.0f, 0.0f, 1.0f);
    state->wind_speed = 30.0f;
    state->water_height = -0.5f;
    state->cloud_height = 1200.0f;
    state->fog_start = (f32)(((VAST_TILES_PER_SIDE - 1) / 2) - 2) * state->tile_world_size;
    state->fog_end = (f32)((VAST_TILES_PER_SIDE - 1) / 2) * state->tile_world_size;

    /* Stamp data */
    state->stamp_gutter = 2;
    state->stamp_core_size = state->resolution_base_stampmap;
    state->stamp_texture_size = state->stamp_core_size + state->stamp_gutter * 2;
    state->stamp_buf = VAST_NULL;
    state->stamp_strength = 50.0f;
}

VAST_API VAST_INLINE void vast_state_reset(vast_state *state)
{
    /* Reset transient memory */
    state->memory_region_transient.offset = 0;

    /* Reset draw calls accumulators */
    state->rendering_draw_calls_terrain = 0;
    state->rendering_draw_calls_water = 0;
    state->rendering_draw_calls_sky = 0;
    state->rendering_draw_calls_post = 0;
    state->rendering_draw_calls_ui = 0;

    /* Rendering Culling/Occlusion/Vertices/Indices */
    state->rendering_objects_culled = 0;
    state->rendering_objects_culled_count = 0;
    state->rendering_objects_occluded = 0;
    state->rendering_objects_occluded_count = 0;
    state->rendering_vertices_count = 0;
    state->rendering_indices_count = 0;
}

/* #############################################################################
 * # [SECTION] OpenGL Shader Compilation and Creation
 * #############################################################################
 */
VAST_API i32 vast_opengl_shader_compile(
    vast_platform_state *platform_state,
    s8 *shaderCode,
    u32 shader_code_size,
    u32 shaderType)
{
    vast_opengl_api *opengl = &platform_state->graphics.opengl;

    u32 shaderId = opengl->glCreateShader(shaderType);
    i32 success = 0;
    i32 shaderSize = (i32)shader_code_size;

    opengl->glShaderSource(shaderId, 1, &shaderCode, &shaderSize);
    opengl->glCompileShader(shaderId);
    opengl->glGetShaderiv(shaderId, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        s8 vast_opengl_shader_info_log[1024];

        opengl->glGetShaderInfoLog(shaderId, sizeof(vast_opengl_shader_info_log), 0, vast_opengl_shader_info_log);

        platform_state->api.io_print("[opengl] shader compilation error:\n");
        platform_state->api.io_print(vast_opengl_shader_info_log);
        platform_state->api.io_print("\n");

        opengl->glDeleteShader(shaderId);

        return -1;
    }

    return (i32)shaderId;
}

VAST_API i32 vast_opengl_shader_create(
    vast_platform_state *platform_state,
    u32 *shader_program,
    s8 *shader_vertex_code,
    u32 shader_code_vertex_size,
    s8 *shader_fragment_code,
    u32 shader_code_fragment_size)
{
    vast_opengl_api *opengl = &platform_state->graphics.opengl;

    i32 vertex_shader_id;
    i32 fragment_shader_id;
    i32 success = 0;

    vertex_shader_id = vast_opengl_shader_compile(platform_state, shader_vertex_code, shader_code_vertex_size, GL_VERTEX_SHADER);

    if (vertex_shader_id == -1)
    {
        return 0;
    }

    fragment_shader_id = vast_opengl_shader_compile(platform_state, shader_fragment_code, shader_code_fragment_size, GL_FRAGMENT_SHADER);

    if (fragment_shader_id == -1)
    {
        opengl->glDeleteShader((u32)vertex_shader_id);
        return 0;
    }

    *shader_program = opengl->glCreateProgram();
    opengl->glAttachShader(*shader_program, (u32)vertex_shader_id);
    opengl->glAttachShader(*shader_program, (u32)fragment_shader_id);
    opengl->glLinkProgram(*shader_program);
    opengl->glGetProgramiv(*shader_program, GL_LINK_STATUS, &success);
    opengl->glDeleteShader((u32)vertex_shader_id);
    opengl->glDeleteShader((u32)fragment_shader_id);

    if (!success)
    {
        s8 vast_opengl_shader_info_log[1024];

        opengl->glGetProgramInfoLog(*shader_program, sizeof(vast_opengl_shader_info_log), 0, vast_opengl_shader_info_log);

        platform_state->api.io_print("[opengl] program creation error:\n");
        platform_state->api.io_print(vast_opengl_shader_info_log);
        platform_state->api.io_print("\n");

        opengl->glDeleteProgram(*shader_program);

        return 0;
    }

    return 1;
}

VAST_API u32 opengl_shader_load(
    vast_platform_state *platform_state,
    vast_shader_header *shader,
    s8 *shader_code_vertex,
    u32 shader_code_vertex_size,
    s8 *shader_code_fragment,
    u32 shader_code_fragment_size)
{
    vast_opengl_api *opengl = &platform_state->graphics.opengl;

    u32 new_program;

    if (!vast_opengl_shader_create(platform_state, &new_program, shader_code_vertex, shader_code_vertex_size, shader_code_fragment, shader_code_fragment_size))
    {
        platform_state->api.io_print("[opengl] compile failed, keeping old shader is present\n");
        shader->had_failure = 1;
        return 0;
    }

    shader->had_failure = 0;

    /* If there has been already a shader created delete the old one */
    if (shader->created)
    {
        opengl->glDeleteProgram(shader->program);
    }

    shader->program = new_program;

    opengl->glUseProgram(shader->program);

    shader->created = 1;

    return 1;
}

#endif /* VAST_STATE_H */
