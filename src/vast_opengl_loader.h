#ifndef VAST_OPENGL_LOADER_H
#define VAST_OPENGL_LOADER_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h"      /* Basic types (u8, u32, ...)    */
#include "vast_opengl_api.h" /* OpenGL function pointers      */

/* #############################################################################
 * # [SECTION] OpenGL Function Loader
 * #############################################################################
 */
typedef void *(*vast_opengl_proc)(void);
typedef vast_opengl_proc (*vast_opengl_function_loader)(s8 *function_name);

VAST_API VAST_INLINE u8 vast_opengl_load_functions(vast_opengl_function_loader load, vast_opengl_api *opengl)
{
    if (!load || !opengl)
    {
        return 0;
    }

#ifdef _MSC_VER
#pragma warning(disable : 4068)
#endif
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-function-type"

    /* OpenGL 1.1 functions */
    opengl->glClearColor = (PFNGLCLEARCOLORPROC)load("glClearColor");
    opengl->glClear = (PFNGLCLEARPROC)load("glClear");
    opengl->glPolygonMode = (PFNGLPOLYGONMODEPROC)load("glPolygonMode");
    opengl->glViewport = (PFNGLVIEWPORTPROC)load("glViewport");
    opengl->glEnable = (PFNGLENABLEPROC)load("glEnable");
    opengl->glDisable = (PFNGLDISABLEPROC)load("glDisable");
    opengl->glGetString = (PFNGLGETSTRINGPROC)load("glGetString");
    opengl->glGenTextures = (PFNGLGENTEXTURESPROC)load("glGenTextures");
    opengl->glBindTexture = (PFNGLBINDTEXTUREPROC)load("glBindTexture");
    opengl->glTexImage1D = (PFNGLTEXIMAGE1DPROC)load("glTexImage1D");
    opengl->glTexImage2D = (PFNGLTEXIMAGE2DPROC)load("glTexImage2D");
    opengl->glTexSubImage2D = (PFNGLTEXSUBIMAGE2DPROC)load("glTexSubImage2D");
    opengl->glTexParameteri = (PFNGLTEXPARAMETERIPROC)load("glTexParameteri");
    opengl->glTexParameterf = (PFNGLTEXPARAMETERFPROC)load("glTexParameterf");
    opengl->glPixelStorei = (PFNGLPIXELSTOREIPROC)load("glPixelStorei");
    opengl->glReadPixels = (PFNGLREADPIXELSPROC)load("glReadPixels");
    opengl->glBlendFunc = (PFNGLBLENDFUNCPROC)load("glBlendFunc");
    opengl->glGetIntegerv = (PFNGLGETINTEGERVPROC)load("glGetIntegerv");
    opengl->glCullFace = (PFNGLCULLFACEPROC)load("glCullFace");
    opengl->glDrawElements = (PFNGLDRAWELEMENTSPROC)load("glDrawElements");
    opengl->glDepthMask = (PFNGLDEPTHMASKPROC)load("glDepthMask");
    opengl->glDepthFunc = (PFNGLDEPTHFUNCPROC)load("glDepthFunc");
    opengl->glGetTexImage = (PFNGLGETTEXIMAGEPROC)load("glGetTexImage");

    /* Opengl 1.1+ until current */
    opengl->glCreateShader = (PFNGLCREATESHADERPROC)load("glCreateShader");
    opengl->glCreateProgram = (PFNGLCREATEPROGRAMPROC)load("glCreateProgram");
    opengl->glDeleteProgram = (PFNGLDELETEPROGRAMPROC)load("glDeleteProgram");
    opengl->glAttachShader = (PFNGLATTACHSHADERPROC)load("glAttachShader");
    opengl->glShaderSource = (PFNGLSHADERSOURCEPROC)load("glShaderSource");
    opengl->glCompileShader = (PFNGLCOMPILESHADERPROC)load("glCompileShader");
    opengl->glGetShaderiv = (PFNGLGETSHADERIVPROC)load("glGetShaderiv");
    opengl->glGetShaderInfoLog = (PFNGLGETSHADERINFOLOGPROC)load("glGetShaderInfoLog");
    opengl->glLinkProgram = (PFNGLLINKPROGRAMPROC)load("glLinkProgram");
    opengl->glGetProgramiv = (PFNGLGETPROGRAMIVPROC)load("glGetProgramiv");
    opengl->glGetProgramInfoLog = (PFNGLGETPROGRAMINFOLOGPROC)load("glGetProgramInfoLog");
    opengl->glDeleteShader = (PFNGLDELETESHADERPROC)load("glDeleteShader");
    opengl->glDrawArrays = (PFNGLDRAWARRAYSPROC)load("glDrawArrays");
    opengl->glDrawElementsInstanced = (PFNGLDRAWELEMENTSINSTANCEDPROC)load("glDrawElementsInstanced");
    opengl->glUseProgram = (PFNGLUSEPROGRAMPROC)load("glUseProgram");
    opengl->glGenVertexArrays = (PFNGLGENVERTEXARRAYSPROC)load("glGenVertexArrays");
    opengl->glBindVertexArray = (PFNGLBINDVERTEXARRAYPROC)load("glBindVertexArray");
    opengl->glGetUniformLocation = (PFNGLGETUNIFORMLOCATIONPROC)load("glGetUniformLocation");
    opengl->glUniform1f = (PFNGLUNIFORM1FPROC)load("glUniform1f");
    opengl->glUniform1i = (PFNGLUNIFORM1IPROC)load("glUniform1i");
    opengl->glUniform2f = (PFNGLUNIFORM2FPROC)load("glUniform2f");
    opengl->glUniform2i = (PFNGLUNIFORM2IPROC)load("glUniform2i");
    opengl->glUniform3f = (PFNGLUNIFORM3FPROC)load("glUniform3f");
    opengl->glUniform3i = (PFNGLUNIFORM3IPROC)load("glUniform3i");
    opengl->glUniform4f = (PFNGLUNIFORM4FPROC)load("glUniform4f");
    opengl->glUniform4fv = (PFNGLUNIFORM4FVPROC)load("glUniform4fv");
    opengl->glUniformMatrix3fv = (PFNGLUNIFORMMATRIX3FVPROC)load("glUniformMatrix3fv");
    opengl->glUniformMatrix4fv = (PFNGLUNIFORMMATRIX4FVPROC)load("glUniformMatrix4fv");
    opengl->glActiveTexture = (PFNGLACTIVETEXTUREPROC)load("glActiveTexture");
    opengl->glGenerateMipmap = (PFNGLGENERATEMIPMAPPROC)load("glGenerateMipmap");
    opengl->glTexImage3D = (PFNGLTEXIMAGE3DPROC)load("glTexImage3D");
    opengl->glGenBuffers = (PFNGLGENBUFFERSPROC)load("glGenBuffers");
    opengl->glBindBuffer = (PFNGLBINDBUFFERPROC)load("glBindBuffer");
    opengl->glBufferData = (PFNGLBUFFERDATAPROC)load("glBufferData");
    opengl->glBufferSubData = (PFNGLBUFFERSUBDATAPROC)load("glBufferSubData");
    opengl->glEnableVertexAttribArray = (PFNGLENABLEVERTEXATTRIBARRAYPROC)load("glEnableVertexAttribArray");
    opengl->glVertexAttribPointer = (PFNGLVERTEXATTRIBPOINTERPROC)load("glVertexAttribPointer");
    opengl->glVertexAttribIPointer = (PFNGLVERTEXATTRIBIPOINTERPROC)load("glVertexAttribIPointer");
    opengl->glVertexAttribDivisor = (PFNGLVERTEXATTRIBDIVISORPROC)load("glVertexAttribDivisor");
    opengl->glDrawArraysInstanced = (PFNGLDRAWARRAYSINSTANCED)load("glDrawArraysInstanced");
    opengl->glGenFramebuffers = (PFNGLGENFRAMEBUFFERSPROC)load("glGenFramebuffers");
    opengl->glDeleteFramebuffers = (PFNGLDELETEFRAMEBUFFERSPROC)load("glDeleteFramebuffers");
    opengl->glBindFramebuffer = (PFNGLBINDFRAMEBUFFERPROC)load("glBindFramebuffer");
    opengl->glFramebufferTexture2D = (PFNGLFRAMEBUFFERTEXTURE2DPROC)load("glFramebufferTexture2D");
    opengl->glFramebufferTextureLayer = (PFNGLFRAMEBUFFERTEXTURELAYERPROC)load("glFramebufferTextureLayer");
    opengl->glGenRenderbuffers = (PFNGLGENRENDERBUFFERSPROC)load("glGenRenderbuffers");
    opengl->glBindRenderbuffer = (PFNGLBINDRENDERBUFFERPROC)load("glBindRenderbuffer");
    opengl->glRenderbufferStorage = (PFNGLRENDERBUFFERSTORAGEPROC)load("glRenderbufferStorage");
    opengl->glFramebufferRenderbuffer = (PFNGLFRAMEBUFFERRENDERBUFFERPROC)load("glFramebufferRenderbuffer");

#pragma GCC diagnostic pop

    return 1;
}

#endif /* VAST_OPENGL_LOADER_H */