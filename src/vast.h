#ifndef VAST_H
#define VAST_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h" /* Basic types (u8, u32, ...)    */

/* #############################################################################
 * # [SECTION] Platform Mouse Input
 * #############################################################################
 */
typedef enum vast_platform_input_mouse_keys
{
    /* basic mouse keys */
    VAST_MOUSE_KEY_LEFT,
    VAST_MOUSE_KEY_MIDDLE,
    VAST_MOUSE_KEY_RIGHT,

    /* padding */
    VAST_MOUSE_KEY_UNUSED1,
    VAST_MOUSE_KEY_UNUSED2,
    VAST_MOUSE_KEY_UNUSED3,
    VAST_MOUSE_KEY_UNUSED4,
    VAST_MOUSE_KEY_UNUSED5,

    VAST_MOUSE_KEYS_COUNT

} vast_platform_input_mouse_keys;

typedef struct vast_platform_input_mouse
{
    i32 dx;     /* Relative movement delta for x  */
    i32 dy;     /* Relative movement delta for y  */
    i32 x;      /* Mouse position on screen for x */
    i32 y;      /* Mouse position on screen for y */
    f32 scroll; /* Mouse scroll wheel delta       */

    u8 keys_is_down[VAST_MOUSE_KEYS_COUNT];
    u8 keys_was_down[VAST_MOUSE_KEYS_COUNT];

} vast_platform_input_mouse;

/* #############################################################################
 * # [SECTION] Platform Keyboard Input
 * #############################################################################
 */
typedef enum vast_platform_input_keyboard_keys
{
    /* numbers */
    VAST_KEYBOARD_KEY_0,
    VAST_KEYBOARD_KEY_1,
    VAST_KEYBOARD_KEY_2,
    VAST_KEYBOARD_KEY_3,
    VAST_KEYBOARD_KEY_4,
    VAST_KEYBOARD_KEY_5,
    VAST_KEYBOARD_KEY_6,
    VAST_KEYBOARD_KEY_7,
    VAST_KEYBOARD_KEY_8,
    VAST_KEYBOARD_KEY_9,

    /* letters */
    VAST_KEYBOARD_KEY_A,
    VAST_KEYBOARD_KEY_B,
    VAST_KEYBOARD_KEY_C,
    VAST_KEYBOARD_KEY_D,
    VAST_KEYBOARD_KEY_E,
    VAST_KEYBOARD_KEY_F,
    VAST_KEYBOARD_KEY_G,
    VAST_KEYBOARD_KEY_H,
    VAST_KEYBOARD_KEY_I,
    VAST_KEYBOARD_KEY_J,
    VAST_KEYBOARD_KEY_K,
    VAST_KEYBOARD_KEY_L,
    VAST_KEYBOARD_KEY_M,
    VAST_KEYBOARD_KEY_N,
    VAST_KEYBOARD_KEY_O,
    VAST_KEYBOARD_KEY_P,
    VAST_KEYBOARD_KEY_Q,
    VAST_KEYBOARD_KEY_R,
    VAST_KEYBOARD_KEY_S,
    VAST_KEYBOARD_KEY_T,
    VAST_KEYBOARD_KEY_U,
    VAST_KEYBOARD_KEY_V,
    VAST_KEYBOARD_KEY_W,
    VAST_KEYBOARD_KEY_X,
    VAST_KEYBOARD_KEY_Y,
    VAST_KEYBOARD_KEY_Z,

    /* function keys */
    VAST_KEYBOARD_KEY_F1,
    VAST_KEYBOARD_KEY_F2,
    VAST_KEYBOARD_KEY_F3,
    VAST_KEYBOARD_KEY_F4,
    VAST_KEYBOARD_KEY_F5,
    VAST_KEYBOARD_KEY_F6,
    VAST_KEYBOARD_KEY_F7,
    VAST_KEYBOARD_KEY_F8,
    VAST_KEYBOARD_KEY_F9,
    VAST_KEYBOARD_KEY_F10,
    VAST_KEYBOARD_KEY_F11,
    VAST_KEYBOARD_KEY_F12,

    /* control keys */
    VAST_KEYBOARD_KEY_CONTROL,
    VAST_KEYBOARD_KEY_RETURN,
    VAST_KEYBOARD_KEY_SPACE,
    VAST_KEYBOARD_KEY_SHIFT,
    VAST_KEYBOARD_KEY_TAB,
    VAST_KEYBOARD_KEY_ALT,
    VAST_KEYBOARD_KEY_ESCAPE,

    /* movement/arrow keys */
    VAST_KEYBOARD_KEY_LEFT,
    VAST_KEYBOARD_KEY_UP,
    VAST_KEYBOARD_KEY_RIGHT,
    VAST_KEYBOARD_KEY_DOWN,

    /* others */
    VAST_KEYBOARD_KEY_PLUS,
    VAST_KEYBOARD_KEY_MINUS,
    VAST_KEYBOARD_KEY_POINT,
    VAST_KEYBOARD_KEY_COMMA,

    /* padding */
    VAST_KEYBOARD_KEY_UNUSED3,

    VAST_KEYBORD_KEYS_COUNT

} vast_platform_input_keyboard_keys;

/*
    Key Pressed:   keys_is_down[VAST_KEYBOARD_KEY_A] && !keys_was_down[VAST_KEYBOARD_KEY_A]
    Key Released: !keys_is_down[VAST_KEYBOARD_KEY_A] &&  keys_was_down[VAST_KEYBOARD_KEY_A]
*/
typedef struct vast_platform_input_keyboard
{
    u8 keys_is_down[VAST_KEYBORD_KEYS_COUNT];
    u8 keys_was_down[VAST_KEYBORD_KEYS_COUNT];

} vast_platform_input_keyboard;

/* #############################################################################
 * # [SECTION] Platform Controller Input
 * #############################################################################
 */
typedef struct vast_platform_input_controller
{
    u8 connected;

    u8 button_a;
    u8 button_b;
    u8 button_x;
    u8 button_y;
    u8 shoulder_left;
    u8 shoulder_right;
    u8 trigger_left;
    u8 trigger_right;
    u8 dpad_up;
    u8 dpad_down;
    u8 dpad_left;
    u8 dpad_right;
    u8 stick_left;
    u8 stick_right;
    u8 start;
    u8 back;
    f32 stick_left_x;
    f32 stick_left_y;
    f32 stick_right_x;
    f32 stick_right_y;
    f32 trigger_left_value;
    f32 trigger_right_value;

} vast_platform_input_controller;

/* #############################################################################
 * # [SECTION] Platform Input
 * #############################################################################
 */
typedef struct vast_platform_input
{
    vast_platform_input_mouse mouse;
    vast_platform_input_keyboard keyboard;
    vast_platform_input_controller controller;

} vast_platform_input;

/* #############################################################################
 * # [SECTION] Platform Window
 * #############################################################################
 */
typedef enum vast_platform_window_mode
{
    VAST_PLATFORM_WINDOW_MODE_WINDOWED = 0,
    VAST_PLATFORM_WINDOW_MODE_BORDERLESS = 1,
    VAST_PLATFORM_WINDOW_MODE_FULLSCREEN = 2
} vast_platform_window_mode;

typedef struct vast_platform_window
{
    u8 size_changed;
    u8 clear_color_changed;
    u8 title_changed;
    u8 window_mode_changed;

    vast_platform_window_mode window_mode;

    u8 active;
    u8 minimized;

    u32 width;
    u32 height;

    f32 clear_color_r;
    f32 clear_color_g;
    f32 clear_color_b;
    f32 clear_color_a;

    s8 *title;

} vast_platform_window;

/* #############################################################################
 * # [SECTION] Platform API
 * #############################################################################
 */
typedef u8 (*vast_platform_api_io_print)(s8 *string);
typedef u8 (*vast_platform_api_io_file_size)(s8 *filename, u32 *file_size);
typedef u8 (*vast_platform_api_io_file_mod_signature)(s8 *filename, u32 *file_mod_signature);
typedef u8 (*vast_platform_api_io_file_read)(s8 *filename, u8 *buffer, u32 buffer_size);
typedef u8 (*vast_platform_api_io_file_write)(s8 *filename, u8 *buffer, u32 buffer_size);
typedef f64 (*vast_platform_api_time_ms_current)(void);

typedef struct vast_platform_api
{
    vast_platform_api_io_print io_print;
    vast_platform_api_io_file_size io_file_size;
    vast_platform_api_io_file_mod_signature io_file_mod_signature;
    vast_platform_api_io_file_read io_file_read;
    vast_platform_api_io_file_write io_file_write;
    vast_platform_api_time_ms_current time_ms_current;

} vast_platform_api;

/* #############################################################################
 * # [SECTION] Platform Memory
 * #############################################################################
 */
typedef struct vast_platform_memory
{
    u8 *data;   /* The memory allocated by the platform */
    u32 size;   /* The total size of memory             */
    u32 offset; /* The current offset in memory         */

} vast_platform_memory;

/* #############################################################################
 * # [SECTION] Platform Sound
 * #############################################################################
 */
typedef struct vast_platform_sound
{
    u8 active;              /* Is platform sound available? */
    u32 samples_per_second; /* Samples per second           */
    u32 samples_count;      /* The size of the sound buffer */
    i16 *samples;           /* The sound buffer data        */

} vast_platform_sound;

/* #############################################################################
 * # [SECTION] Platform Timing
 * #############################################################################
 */
typedef struct vast_platform_timing
{
    i32 frame_count;       /* Frames processed count               */
    f64 frame_rate;        /* Frame Rate per second                */
    u32 frame_rate_target; /* Targeted Frame rate per second       */
    f64 frame_rate_raw;    /* Frame Rate per second raw (no cap)   */
    f64 time_elapsed;      /* Total elapsed time in seconds        */
    f64 time_delta;        /* Current render frame time in seconds */

} vast_platform_timing;

/* #############################################################################
 * # [SECTION] Temporary OpenGL calls
 * #############################################################################
 */
/* clang-format off */
#define GL_TRUE                     1
#define GL_FALSE                    0
#define GL_UNSIGNED_SHORT           0x1403
#define GL_FLOAT                    0x1406
#define GL_TRIANGLES                0x0004
#define GL_TRIANGLE_STRIP           0x0005
#define GL_TRIANGLE_FAN             0x0006
#define GL_COLOR_BUFFER_BIT         0x00004000
#define GL_DEPTH_BUFFER_BIT         0x00000100
#define GL_FRAMEBUFFER_SRGB         0x8DB9
#define GL_MULTISAMPLE              0x809D
#define GL_COMPILE_STATUS           0x8B81
#define GL_VERTEX_SHADER            0x8B31
#define GL_FRAGMENT_SHADER          0x8B30
#define GL_LINK_STATUS              0x8B82
#define GL_VENDOR                   0x1F00
#define GL_RENDERER                 0x1F01
#define GL_VERSION                  0x1F02
#define GL_STREAM_DRAW              0x88E0
#define GL_STATIC_DRAW              0x88E4
#define GL_DYNAMIC_DRAW             0x88E8
#define GL_ARRAY_BUFFER             0x8892
#define GL_ELEMENT_ARRAY_BUFFER     0x8893
#define GL_BYTE                     0x1400
#define GL_UNSIGNED_BYTE            0x1401
#define GL_UNSIGNED_INT             0x1405
#define GL_TEXTURE_1D               0x0DE0
#define GL_TEXTURE_2D               0x0DE1
#define GL_TEXTURE_2D_ARRAY         0x8C1A
#define GL_TEXTURE_3D               0x806F
#define GL_MAX_3D_TEXTURE_SIZE      0x8073
#define GL_NEAREST                  0x2600
#define GL_LINEAR                   0x2601
#define GL_LINEAR_MIPMAP_LINEAR     0x2703
#define GL_REPEAT                   0x2901
#define GL_TEXTURE_MIN_FILTER       0x2801
#define GL_TEXTURE_MAG_FILTER       0x2800
#define GL_TEXTURE_WRAP_S           0x2802
#define GL_TEXTURE_WRAP_T           0x2803
#define GL_TEXTURE_WRAP_R           0x8072
#define GL_TEXTURE_BASE_LEVEL       0x813C
#define GL_TEXTURE_MAX_LEVEL        0x813D
#define GL_CLAMP_TO_EDGE            0x812F
#define GL_PACK_ALIGNMENT           0x0D05
#define GL_UNPACK_ALIGNMENT         0x0CF5
#define GL_RG                       0x8227
#define GL_RGB                      0x1907
#define GL_RGBA                     0x1908
#define GL_RG8                      0x822B
#define GL_RGB8                     0x8051
#define GL_RGBA8                    0x8058
#define GL_RGB16F                   0x881B
#define GL_RGB32F                   0x8815
#define GL_RGBA16F                  0x881A
#define GL_RED                      0x1903
#define GL_RED_INTEGER              0x8D94
#define GL_R8                       0x8229
#define GL_R8UI                     0x8232
#define GL_R8_SNORM                 0x8F94
#define GL_R16UI                    0x8234
#define GL_R32F                     0x822E
#define GL_RG32F                    0x8230
#define GL_TEXTURE0                 0x84C0
#define GL_TEXTURE1                 0x84C1
#define GL_TEXTURE2                 0x84C2
#define GL_TEXTURE3                 0x84C3
#define GL_BLEND                    0x0BE2
#define GL_SRC_ALPHA                0x0302
#define GL_ONE_MINUS_SRC_ALPHA      0x0303
#define GL_DEPTH_TEST               0x0B71
#define GL_LEQUAL                   0x0203
#define GL_LESS                     0x0201
#define GL_POINT                    0x1B00
#define GL_LINE                     0x1B01
#define GL_FILL                     0x1B02
#define GL_BACK                     0x0405
#define GL_FRONT_AND_BACK           0x0408
#define GL_CULL_FACE                0x0B44
#define GL_FRAMEBUFFER              0x8D40
#define GL_RENDERBUFFER             0x8D41
#define GL_PIXEL_PACK_BUFFER        0x88EB
#define GL_COLOR_ATTACHMENT0        0x8CE0
#define GL_DEPTH_ATTACHMENT         0x8D00
#define GL_DEPTH_COMPONENT24        0x81A6
#define GL_MAX_TEXTURE_SIZE         0x0D33
#define GL_MAX_3D_TEXTURE_SIZE      0x8073
#define GL_MAX_TEXTURE_IMAGE_UNITS  0x8872
#define GL_SHADING_LANGUAGE_VERSION 0x8B8C
#define GL_NUM_EXTENSIONS           0x821D
#define GL_MAX_ARRAY_TEXTURE_LAYERS 0x88FF
#define GL_CONTEXT_PROFILE_MASK     0x9126
#define GL_CONTEXT_CORE_PROFILE_BIT 0x00000001
/* clang-format on */

/* OpenGL 1.1 functions */
typedef void (*PFNGLCLEARCOLORPROC)(f32 red, f32 green, f32 blue, f32 alpha);
typedef void (*PFNGLCLEARPROC)(u32 mask);
typedef void (*PFNGLPOLYGONMODEPROC)(u32 face, u32 mode);
typedef void (*PFNGLVIEWPORTPROC)(i32 x, i32 y, i32 width, i32 height);
typedef void (*PFNGLENABLEPROC)(u32 cap);
typedef void (*PFNGLDISABLEPROC)(u32 cap);
typedef u8 *(*PFNGLGETSTRINGPROC)(u32 name);
typedef void (*PFNGLGENTEXTURESPROC)(i32 n, u32 *textures);
typedef void (*PFNGLBINDTEXTUREPROC)(u32 target, u32 texture);
typedef void (*PFNGLTEXIMAGE1DPROC)(u32 target, i32 level, i32 internalformat, i32 width, i32 border, i32 format, u32 type, void *pixels);
typedef void (*PFNGLTEXIMAGE2DPROC)(u32 target, i32 level, i32 internalformat, i32 width, i32 height, i32 border, i32 format, u32 type, void *pixels);
typedef void (*PFNGLTEXSUBIMAGE2DPROC)(u32 target, i32 level, i32 xoffset, i32 yoffset, i32 width, i32 height, i32 format, u32 type, void *pixels);
typedef void (*PFNGLTEXPARAMETERIPROC)(u32 target, u32 pname, i32 param);
typedef void (*PFNGLTEXPARAMETERFPROC)(u32 target, u32 pname, f32 param);
typedef void (*PFNGLPIXELSTOREIPROC)(u32 pname, i32 param);
typedef void (*PFNGLREADPIXELSPROC)(i32 x, i32 y, i32 width, i32 height, i32 format, i32 type, void *pixels);
typedef void (*PFNGLBLENDFUNCPROC)(u32 sfactor, u32 dfactor);
typedef void (*PFNGLGETINTEGERVPROC)(u32 pname, i32 *params);
typedef void (*PFNGLCULLFACEPROC)(u32 mode);
typedef void (*PFNGLDRAWELEMENTSPROC)(u32 mode, i32 count, i32 type, void *indices);
typedef void (*PFNGLDEPTHMASKPROC)(u8 flag);
typedef void (*PFNGLDEPTHFUNCPROC)(i32 func);
typedef void (*PFNGLGETTEXIMAGEPROC)(u32 target, i32 level, u32 format, u32 type, void *pixels);

/* Opengl 1.1+ until current */
typedef u32 (*PFNGLCREATESHADERPROC)(u32 shaderType);
typedef u32 (*PFNGLCREATEPROGRAMPROC)(void);
typedef void (*PFNGLDELETEPROGRAMPROC)(u32 program);
typedef void (*PFNGLATTACHSHADERPROC)(u32 program, u32 shader);
typedef void (*PFNGLSHADERSOURCEPROC)(u32 shader, i32 count, s8 **string, i32 *length);
typedef void (*PFNGLCOMPILESHADERPROC)(u32 shader);
typedef void (*PFNGLGETSHADERIVPROC)(u32 shader, u32 pname, i32 *params);
typedef void (*PFNGLGETSHADERINFOLOGPROC)(u32 shader, i32 maxLength, i32 *length, s8 *infoLog);
typedef void (*PFNGLLINKPROGRAMPROC)(u32 program);
typedef void (*PFNGLGETPROGRAMIVPROC)(u32 program, u32 pname, i32 *params);
typedef void (*PFNGLGETPROGRAMINFOLOGPROC)(u32 program, i32 maxLength, i32 *length, s8 *infoLog);
typedef void (*PFNGLDELETESHADERPROC)(u32 shader);
typedef void (*PFNGLDRAWARRAYSPROC)(u32 mode, i32 first, i32 count);
typedef void (*PFNGLDRAWELEMENTSINSTANCEDPROC)(u32 mode, i32 count, u32 type, void *indices, i32 primcount);
typedef void (*PFNGLUSEPROGRAMPROC)(u32 program);
typedef void (*PFNGLGENVERTEXARRAYSPROC)(i32 n, u32 *arrays);
typedef void (*PFNGLBINDVERTEXARRAYPROC)(u32 array);
typedef i32 (*PFNGLGETUNIFORMLOCATIONPROC)(u32 program, s8 *name);
typedef void (*PFNGLUNIFORM1FPROC)(i32 location, f32 v0);
typedef void (*PFNGLUNIFORM1IPROC)(i32 location, i32 v0);
typedef void (*PFNGLUNIFORM2FPROC)(i32 location, f32 v0, f32 v1);
typedef void (*PFNGLUNIFORM2IPROC)(i32 location, i32 v0, i32 v1);
typedef void (*PFNGLUNIFORM3FPROC)(i32 location, f32 v0, f32 v1, f32 v2);
typedef void (*PFNGLUNIFORM3IPROC)(i32 location, i32 v0, i32 v1, i32 v2);
typedef void (*PFNGLUNIFORM4FPROC)(i32 location, f32 v0, f32 v1, f32 v2, f32 v3);
typedef void (*PFNGLUNIFORM4FVPROC)(i32 location, i32 count, f32 *value);
typedef void (*PFNGLUNIFORMMATRIX3FVPROC)(i32 location, i32 count, u8 transpose, f32 *value);
typedef void (*PFNGLUNIFORMMATRIX4FVPROC)(i32 location, i32 count, u8 transpose, f32 *value);
typedef void (*PFNGLACTIVETEXTUREPROC)(u32 texture);
typedef void (*PFNGLTEXIMAGE3DPROC)(u32 target, i32 level, i32 internalFormat, i32 width, i32 height, i32 depth, i32 border, u32 format, u32 type, void *data);
typedef void (*PFNGLGENERATEMIPMAPPROC)(u32 target);
typedef void (*PFNGLGENBUFFERSPROC)(i32 n, u32 *buffers);
typedef void (*PFNGLBINDBUFFERPROC)(u32 target, u32 buffer);
typedef void (*PFNGLBUFFERDATAPROC)(u32 target, i32 size, void *data, u32 usage);
typedef void (*PFNGLBUFFERSUBDATAPROC)(u32 target, i32 *offset, i32 size, void *data);
typedef void (*PFNGLENABLEVERTEXATTRIBARRAYPROC)(u32 index);
typedef void (*PFNGLVERTEXATTRIBPOINTERPROC)(u32 index, i32 size, u32 type, u8 normalized, i32 stride, void *pointer);
typedef void (*PFNGLVERTEXATTRIBIPOINTERPROC)(u32 index, i32 size, u32 type, i32 stride, void *pointer);
typedef void (*PFNGLVERTEXATTRIBDIVISORPROC)(u32 index, u32 divisor);
typedef void (*PFNGLDRAWARRAYSINSTANCED)(i32 mode, i32 first, i32 count, u32 primcount);
typedef void (*PFNGLGENFRAMEBUFFERSPROC)(i32 n, u32 *ids);
typedef void (*PFNGLDELETEFRAMEBUFFERSPROC)(i32 n, u32 *framebuffers);
typedef void (*PFNGLBINDFRAMEBUFFERPROC)(u32 target, u32 framebuffer);
typedef void (*PFNGLFRAMEBUFFERTEXTURE2DPROC)(u32 target, u32 attachment, u32 textarget, u32 texture, i32 level);
typedef void (*PFNGLFRAMEBUFFERTEXTURELAYERPROC)(u32 target, u32 attachment, u32 texture, i32 level, i32 layer);
typedef void (*PFNGLGENRENDERBUFFERSPROC)(i32 n, u32 *renderbuffers);
typedef void (*PFNGLBINDRENDERBUFFERPROC)(u32 target, u32 renderbuffer);
typedef void (*PFNGLRENDERBUFFERSTORAGEPROC)(u32 target, u32 internalformat, i32 width, i32 height);
typedef void (*PFNGLFRAMEBUFFERRENDERBUFFERPROC)(u32 target, u32 attachment, u32 renderbuffertarget, u32 renderbuffer);

typedef struct vast_opengl_api
{
    /* OpenGL basic information */
    s8 *gl_version;
    s8 *gl_renderer;
    s8 *gl_vendor;
    s8 *gl_shading_language_version;
    i32 gl_context_profile_mask;
    i32 gl_num_extensions;
    i32 gl_max_texture_size;
    i32 gl_max_3d_texture_size;
    i32 gl_max_array_texture_layer;
    i32 gl_max_texture_image_units;

    /* OpenGL 1.1 functions */
    PFNGLCLEARCOLORPROC glClearColor;
    PFNGLCLEARPROC glClear;
    PFNGLPOLYGONMODEPROC glPolygonMode;
    PFNGLVIEWPORTPROC glViewport;
    PFNGLENABLEPROC glEnable;
    PFNGLDISABLEPROC glDisable;
    PFNGLGETSTRINGPROC glGetString;
    PFNGLGENTEXTURESPROC glGenTextures;
    PFNGLBINDTEXTUREPROC glBindTexture;
    PFNGLTEXIMAGE1DPROC glTexImage1D;
    PFNGLTEXIMAGE2DPROC glTexImage2D;
    PFNGLTEXSUBIMAGE2DPROC glTexSubImage2D;
    PFNGLTEXPARAMETERIPROC glTexParameteri;
    PFNGLTEXPARAMETERFPROC glTexParameterf;
    PFNGLPIXELSTOREIPROC glPixelStorei;
    PFNGLREADPIXELSPROC glReadPixels;
    PFNGLBLENDFUNCPROC glBlendFunc;
    PFNGLGETINTEGERVPROC glGetIntegerv;
    PFNGLCULLFACEPROC glCullFace;
    PFNGLDRAWELEMENTSPROC glDrawElements;
    PFNGLDEPTHMASKPROC glDepthMask;
    PFNGLDEPTHFUNCPROC glDepthFunc;
    PFNGLGETTEXIMAGEPROC glGetTexImage;

    /* Opengl 1.1+ until current */
    PFNGLCREATESHADERPROC glCreateShader;
    PFNGLCREATEPROGRAMPROC glCreateProgram;
    PFNGLDELETEPROGRAMPROC glDeleteProgram;
    PFNGLATTACHSHADERPROC glAttachShader;
    PFNGLSHADERSOURCEPROC glShaderSource;
    PFNGLCOMPILESHADERPROC glCompileShader;
    PFNGLGETSHADERIVPROC glGetShaderiv;
    PFNGLGETSHADERINFOLOGPROC glGetShaderInfoLog;
    PFNGLLINKPROGRAMPROC glLinkProgram;
    PFNGLGETPROGRAMIVPROC glGetProgramiv;
    PFNGLGETPROGRAMINFOLOGPROC glGetProgramInfoLog;
    PFNGLDELETESHADERPROC glDeleteShader;
    PFNGLDRAWARRAYSPROC glDrawArrays;
    PFNGLDRAWELEMENTSINSTANCEDPROC glDrawElementsInstanced;
    PFNGLUSEPROGRAMPROC glUseProgram;
    PFNGLGENVERTEXARRAYSPROC glGenVertexArrays;
    PFNGLBINDVERTEXARRAYPROC glBindVertexArray;
    PFNGLGETUNIFORMLOCATIONPROC glGetUniformLocation;
    PFNGLUNIFORM1FPROC glUniform1f;
    PFNGLUNIFORM1IPROC glUniform1i;
    PFNGLUNIFORM2FPROC glUniform2f;
    PFNGLUNIFORM2IPROC glUniform2i;
    PFNGLUNIFORM3FPROC glUniform3f;
    PFNGLUNIFORM3IPROC glUniform3i;
    PFNGLUNIFORM4FPROC glUniform4f;
    PFNGLUNIFORM4FVPROC glUniform4fv;
    PFNGLUNIFORMMATRIX3FVPROC glUniformMatrix3fv;
    PFNGLUNIFORMMATRIX4FVPROC glUniformMatrix4fv;
    PFNGLACTIVETEXTUREPROC glActiveTexture;
    PFNGLTEXIMAGE3DPROC glTexImage3D;
    PFNGLGENERATEMIPMAPPROC glGenerateMipmap;
    PFNGLGENBUFFERSPROC glGenBuffers;
    PFNGLBINDBUFFERPROC glBindBuffer;
    PFNGLBUFFERDATAPROC glBufferData;
    PFNGLBUFFERSUBDATAPROC glBufferSubData;
    PFNGLENABLEVERTEXATTRIBARRAYPROC glEnableVertexAttribArray;
    PFNGLVERTEXATTRIBPOINTERPROC glVertexAttribPointer;
    PFNGLVERTEXATTRIBIPOINTERPROC glVertexAttribIPointer;
    PFNGLVERTEXATTRIBDIVISORPROC glVertexAttribDivisor;
    PFNGLDRAWARRAYSINSTANCED glDrawArraysInstanced;
    PFNGLGENFRAMEBUFFERSPROC glGenFramebuffers;
    PFNGLDELETEFRAMEBUFFERSPROC glDeleteFramebuffers;
    PFNGLBINDFRAMEBUFFERPROC glBindFramebuffer;
    PFNGLFRAMEBUFFERTEXTURE2DPROC glFramebufferTexture2D;
    PFNGLFRAMEBUFFERTEXTURELAYERPROC glFramebufferTextureLayer;
    PFNGLGENRENDERBUFFERSPROC glGenRenderbuffers;
    PFNGLBINDRENDERBUFFERPROC glBindRenderbuffer;
    PFNGLRENDERBUFFERSTORAGEPROC glRenderbufferStorage;
    PFNGLFRAMEBUFFERRENDERBUFFERPROC glFramebufferRenderbuffer;

} vast_opengl_api;

typedef struct vast_platform_graphics
{
    vast_opengl_api opengl;

    u8 vsync_available;
    u8 vsync_enabled;
    u8 vsync_changed;

} vast_platform_graphics;

/* #############################################################################
 * # [SECTION] Single Source of Truth coming from the platform layer
 * #############################################################################
 */
typedef struct vast_platform_state
{
    vast_platform_api api;           /* Platform provided functions */
    vast_platform_window window;     /* Platform window information */
    vast_platform_input input;       /* Platform input              */
    vast_platform_memory memory;     /* Platform memory             */
    vast_platform_sound sound;       /* Platform sound              */
    vast_platform_timing timing;     /* Platform timing             */
    vast_platform_graphics graphics; /* Platform provided graphics  */

    u8 running;
    u8 application_initialized;

} vast_platform_state;

/* #############################################################################
 * # [SECTION] Helper Functions
 * #############################################################################
 */
void *vast_memory_allocate(vast_platform_memory *memory, u32 size)
{
    /* Align to 8 bytes */
    u32 aligned_size = (size + 7u) & ~7u;

    void *ptr;

    if (memory->offset + aligned_size > memory->size)
    {
        return VAST_NULL;
    }

    ptr = (void *)(memory->data + memory->offset);

    memory->offset += aligned_size;

    return ptr;
}

/* #############################################################################
 * # [SECTION] Main entry point (vast_update)
 * #############################################################################
 */
#ifdef VAST_APPLICATION
void vast_update(vast_platform_state *platform_state);

#ifndef VAST_RELEASE
#ifdef _WIN32
#ifdef __clang__
#elif __GNUC__
__attribute((externally_visible))
#endif
i32 DllMainCRTStartup(void)
{
    return 1;
}
#endif /* _WIN32 */
#endif /* VAST_RELEASE */
#else  /* VAST_APPLICATION */

#ifndef VAST_RELEASE
VAST_API VAST_INLINE void vast_update_stub(vast_platform_state *platform_state)
{
    if (!platform_state->memory.data)
    {
        platform_state->api.io_print("[vast][error] The platform layer did not allocate any memory (platform_state->memory.data)!\n");
    }

    if (platform_state->memory.size < 1)
    {
        platform_state->api.io_print("[vast][error] The platform layer did not set memory size (platform_state->memory.size)!\n");
    }

    platform_state->api.io_print("[vast][error] No 'vast_update' function has been set! Using 'vast_update_stub'!\n");
    platform_state->api.io_print("[vast][error] Define the following function in your code:\n\n");
    platform_state->api.io_print("  u8 vast_update(vast_platform_state *platform_state)\n  {\n    /* your code */\n  }\n\n");
    platform_state->api.io_print("[vast][error]\n");

    platform_state->window.clear_color_r = 0.9f;
    platform_state->window.clear_color_g = 0.1f;
    platform_state->window.clear_color_b = 0.1f;
    platform_state->window.clear_color_changed = 1;

    platform_state->window.title = "[vast][error] No 'vast_update' function has been set! Using 'vast_update_stub'!\n";
    platform_state->window.title_changed = 1;
}

typedef void (*vast_update_function)(vast_platform_state *platform_state);

static vast_update_function vast_update = vast_update_stub;
#else /* VAST_RELEASE*/
#include "vast.c"
#endif /* VAST_RELEASE */

#endif /* VAST_APPLICATION */

#endif /* VAST_H */
