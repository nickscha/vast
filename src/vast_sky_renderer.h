#ifndef VAST_SKY_RENDERER_H
#define VAST_SKY_RENDERER_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h"               /* Basic types (u8, u32, ...)    */
#include "vast.h"                     /* Platform State                */
#include "vast_assets.h"              /* Asset Loading                 */
#include "vast_state.h"               /* Vast state struct             */
#include "vast_profiler.h"            /* Profiler metrics              */
#include "vast_camera.h"              /* Camera                        */
#include "vast_math_linear_algebra.h" /* Linear Algebra                */

/* #############################################################################
 * # [SECTION] Sky Renderer
 * #############################################################################
 */
VAST_API void vast_sky_shader_load(vast_platform_state *platform_state, vast_state *state)
{
    vast_opengl_api *gl = &platform_state->graphics.opengl;

    vast_asset asset_vertex = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_VERT_BASE);
    vast_asset asset_fragment = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_FRAG_SKY);

    VAST_ASSERT(asset_vertex.data);
    VAST_ASSERT(asset_fragment.data);

    if (opengl_shader_load(platform_state, &state->sky_shader.header, (s8 *)asset_vertex.data, asset_vertex.size, (s8 *)asset_fragment.data, asset_fragment.size))
    {
        state->sky_shader.loc_iResolution = gl->glGetUniformLocation(state->sky_shader.header.program, "iResolution");
        state->sky_shader.loc_iTime = gl->glGetUniformLocation(state->sky_shader.header.program, "iTime");
        state->sky_shader.loc_camera = gl->glGetUniformLocation(state->sky_shader.header.program, "cameraPos");
        state->sky_shader.loc_camera_basis = gl->glGetUniformLocation(state->sky_shader.header.program, "cameraBasis");
        state->sky_shader.loc_sun_dir = gl->glGetUniformLocation(state->sky_shader.header.program, "sunDir");
        state->sky_shader.loc_noisemap = gl->glGetUniformLocation(state->sky_shader.header.program, "u_noisemap");
        state->sky_shader.loc_wind_data = gl->glGetUniformLocation(state->sky_shader.header.program, "u_wind_data");
        state->sky_shader.loc_cloud_height = gl->glGetUniformLocation(state->sky_shader.header.program, "u_cloud_height");
    }
    else
    {
        platform_state->api.io_print("Cannot compile sky shaders!\n");
    }
}

VAST_API void vast_sky_render(vast_platform_state *platform_state, vast_state *state)
{
    static u8 sky_initialized = 0;
    static u32 sky_vao;
    static f32 camera_basis[9];

    vast_opengl_api *gl = &platform_state->graphics.opengl;

    if (!sky_initialized)
    {
        vast_sky_shader_load(platform_state, state);

        gl->glGenVertexArrays(1, &sky_vao);

        sky_initialized = 1;
    }

    VAST_PROFILER_BEGIN(sky_render);

    /* Construct camera basis */
    /* TODO(nickscha): not really needed. Use camera instead for shader */
    camera_basis[0] = state->camera.right.x;
    camera_basis[1] = state->camera.right.y;
    camera_basis[2] = state->camera.right.z;
    camera_basis[3] = state->camera.up.x;
    camera_basis[4] = state->camera.up.y;
    camera_basis[5] = state->camera.up.z;
    camera_basis[6] = state->camera.forward.x;
    camera_basis[7] = state->camera.forward.y;
    camera_basis[8] = state->camera.forward.z;

    /* Render */
    if (state->rendering_enabled_post)
    {
        gl->glBindFramebuffer(GL_FRAMEBUFFER, state->post_framebuffer_object_id);
    }

    gl->glEnable(GL_DEPTH_TEST);
    gl->glDepthMask(GL_FALSE);
    gl->glDepthFunc(GL_LEQUAL);

    gl->glUseProgram(state->sky_shader.header.program);
    gl->glBindVertexArray(sky_vao);

    gl->glUniform3f(state->sky_shader.loc_iResolution, (f32)platform_state->window.width, (f32)platform_state->window.height, 1.0f);
    gl->glUniform1f(state->sky_shader.loc_iTime, (f32)platform_state->timing.time_elapsed);
    gl->glUniform3f(state->sky_shader.loc_sun_dir, state->sun_direction.x, state->sun_direction.y, state->sun_direction.z);
    gl->glUniform3f(state->sky_shader.loc_camera, state->camera.position.x, state->camera.position.y, state->camera.position.z);
    gl->glUniformMatrix3fv(state->sky_shader.loc_camera_basis, 1, GL_FALSE, camera_basis);
    gl->glUniform4f(state->sky_shader.loc_wind_data, state->wind_direction.x, state->wind_direction.y, state->wind_direction.z, state->wind_speed);
    gl->glUniform1f(state->sky_shader.loc_cloud_height, state->cloud_height);
    gl->glUniform1i(state->sky_shader.loc_noisemap, 0);

    gl->glActiveTexture(GL_TEXTURE0);
    gl->glBindTexture(GL_TEXTURE_2D, state->texture_id_noisemap);

    gl->glDrawArrays(GL_TRIANGLES, 0, 3);

    gl->glDepthMask(GL_TRUE);
    gl->glDepthFunc(GL_LESS);

    state->rendering_draw_calls_sky++;

    if (state->rendering_enabled_post)
    {
        gl->glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    VAST_PROFILER_END(sky_render);
}

#endif /* VAST_SKY_RENDERER_H */