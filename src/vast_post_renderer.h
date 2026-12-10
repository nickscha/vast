#ifndef VAST_POST_RENDERER_H
#define VAST_POST_RENDERER_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h"               /* Basic types (u8, u32, ...)    */
#include "vast.h"                     /* Platform State                */
#include "vast_assets.h"              /* Asset Loading                 */
#include "vast_state.h"               /* Vast state struct             */
#include "vast_math_linear_algebra.h" /* Linear Algebra                */
#include "vast_opengl.h"              /* OpenGL functions              */

/* #############################################################################
 * # [SECTION] Structs and Data
 * #############################################################################
 */
static u32 post_processing_color_texture;
static u32 post_processing_vao;

/* #############################################################################
 * # [SECTION] Post Processing Renderer
 * #############################################################################
 */
VAST_API void vast_post_shader_load(vast_platform_state *platform_state, vast_state *state)
{
    vast_opengl_api *gl = &platform_state->graphics.opengl;

    vast_asset asset_vertex = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_VERT_BASE);
    vast_asset asset_fragment = vast_asset_get(platform_state, &state->memory_region_transient, VAST_ASSET_ID_SHADER_FRAG_POST);

    VAST_ASSERT(asset_vertex.data);
    VAST_ASSERT(asset_fragment.data);

    if (opengl_shader_load(platform_state, &state->post_processing_shader.header, (s8 *)asset_vertex.data, (s8 *)asset_fragment.data))
    {
        state->post_processing_shader.loc_scene_texture = gl->glGetUniformLocation(state->post_processing_shader.header.program, "u_scene_tex");
        state->post_processing_shader.loc_iResolution = gl->glGetUniformLocation(state->post_processing_shader.header.program, "iResolution");
        state->post_processing_shader.loc_iTime = gl->glGetUniformLocation(state->post_processing_shader.header.program, "iTime");
        state->post_processing_shader.loc_sunScreenPos = gl->glGetUniformLocation(state->post_processing_shader.header.program, "u_sunScreenPos");
    }
    else
    {
        platform_state->api.io_print("Cannot compile post processing shaders!\n");
    }
}

VAST_API void vast_post_render_begin(vast_platform_state *platform_state, vast_state *state)
{
    static u8 post_process_initialized = 0;

    static u32 depth_rbo;
    static i32 last_width = 0;
    static i32 last_height = 0;

    vast_opengl_api *gl = &platform_state->graphics.opengl;

    if (!post_process_initialized)
    {
        vast_post_shader_load(platform_state, state);

        gl->glGenFramebuffers(1, &state->post_framebuffer_object_id);
        gl->glBindFramebuffer(GL_FRAMEBUFFER, state->post_framebuffer_object_id);

        gl->glGenTextures(1, &post_processing_color_texture);
        gl->glBindTexture(GL_TEXTURE_2D, post_processing_color_texture);
        gl->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, (i32)platform_state->window.width, (i32)platform_state->window.height, 0, GL_RGBA, GL_FLOAT, VAST_NULL);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        gl->glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        gl->glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, post_processing_color_texture, 0);

        gl->glGenRenderbuffers(1, &depth_rbo);
        gl->glBindRenderbuffer(GL_RENDERBUFFER, depth_rbo);
        gl->glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, (i32)platform_state->window.width, (i32)platform_state->window.height);
        gl->glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depth_rbo);

        gl->glBindFramebuffer(GL_FRAMEBUFFER, 0);

        gl->glGenVertexArrays(1, &post_processing_vao);

        post_process_initialized = 1;
    }

    if (last_width != (i32)platform_state->window.width || last_height != (i32)platform_state->window.height)
    {
        last_width = (i32)platform_state->window.width;
        last_height = (i32)platform_state->window.height;

        gl->glBindTexture(GL_TEXTURE_2D, post_processing_color_texture);
        gl->glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, (i32)platform_state->window.width, (i32)platform_state->window.height, 0, GL_RGBA, GL_FLOAT, VAST_NULL);

        gl->glBindRenderbuffer(GL_RENDERBUFFER, depth_rbo);
        gl->glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, (i32)platform_state->window.width, (i32)platform_state->window.height);
    }

    gl->glBindFramebuffer(GL_FRAMEBUFFER, state->post_framebuffer_object_id);
    gl->glViewport(0, 0, (i32)platform_state->window.width, (i32)platform_state->window.height);
}

VAST_API void vast_post_render_end(vast_platform_state *platform_state, vast_state *state)
{
    vast_opengl_api *gl = &platform_state->graphics.opengl;

    gl->glBindFramebuffer(GL_FRAMEBUFFER, 0);
    gl->glViewport(0, 0, (i32)platform_state->window.width, (i32)platform_state->window.height);
    gl->glDisable(GL_DEPTH_TEST);

    gl->glUseProgram(state->post_processing_shader.header.program);
    gl->glUniform1i(state->post_processing_shader.loc_scene_texture, 0);
    gl->glUniform3f(state->post_processing_shader.loc_iResolution, (f32)platform_state->window.width, (f32)platform_state->window.height, 1.0f);
    gl->glUniform1f(state->post_processing_shader.loc_iTime, (f32)platform_state->timing.time_elapsed);
    gl->glUniform2f(state->post_processing_shader.loc_sunScreenPos, state->sun_screen_position.x, state->sun_screen_position.y);

    gl->glActiveTexture(GL_TEXTURE0);
    gl->glBindTexture(GL_TEXTURE_2D, post_processing_color_texture);
    gl->glBindVertexArray(post_processing_vao);
    gl->glDrawArrays(GL_TRIANGLES, 0, 3);

    state->rendering_draw_calls_post++;
}

#endif /* VAST_POST_RENDERER_H */