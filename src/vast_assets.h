#ifndef VAST_ASSETS_H
#define VAST_ASSETS_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h" /* Basic types (u8, u32, ...)    */
#include "vast.h"       /* Platform memory struct        */

/* #############################################################################
 * # [SECTION] Structs and Types
 * #############################################################################
 */
typedef struct vast_asset
{
    s8 *path;
    u32 size;
    u32 last_mod_time;
    u8 loaded;
    u8 changed;
    u8 *data;

} vast_asset;

typedef enum vast_asset_id
{
    VAST_ASSET_ID_FONT,
    VAST_ASSET_ID_SHADER_VERT_BASE,
    VAST_ASSET_ID_SHADER_FRAG_NOISEMAP,
    VAST_ASSET_ID_SHADER_FRAG_HEIGHTMAP,
    VAST_ASSET_ID_SHADER_FRAG_HEIGHTMAP_MIN_MAX,
    VAST_ASSET_ID_SHADER_FRAG_NORMALMAP,
    VAST_ASSET_ID_SHADER_FRAG_TILE_RENDER,
    VAST_ASSET_ID_SHADER_VERT_TILE_RENDER,
    VAST_ASSET_ID_SHADER_FRAG_WATER,
    VAST_ASSET_ID_SHADER_VERT_WATER,
    VAST_ASSET_ID_SHADER_FRAG_SKY,
    VAST_ASSET_ID_SHADER_FRAG_POST,
    VAST_ASSET_ID_SHADER_FRAG_UI,
    VAST_ASSET_ID_SHADER_VERT_UI,
    VAST_ASSET_ID_COUNT

} vast_asset_id;

/* clang-format off */
static vast_asset vast_assets[VAST_ASSET_ID_COUNT] =
{
    {"assets/font.raw",                           0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/00_vast_base_fullscreen.vs",        0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/00_vast_noisemap.fs",               0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/10_vast_tile_heightmap_texture.fs", 0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/10_vast_tile_heightmap_texture_min_max.fs", 0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/10_vast_tile_normalmap_texture.fs", 0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/20_vast_tile_render.fs",            0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/20_vast_tile_render.vs",            0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/25_vast_water.fs",                  0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/25_vast_water.vs",                  0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/30_vast_sky.fs",                    0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/40_vast_post.fs",                   0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/50_vast_ui.fs",                     0, 0, 0, 0, (u8 *)VAST_NULL},
    {"shaders/50_vast_ui.vs",                     0, 0, 0, 0, (u8 *)VAST_NULL}
};
/* clang-format on */

/* #############################################################################
 * # [SECTION] Helpers
 * #############################################################################
 */
VAST_API VAST_INLINE s8 *vast_assets_u32_to_s8(u32 value, s8 *buffer)
{
    s8 temp[10];
    i32 i;
    i32 j;

    i = 0;
    j = 0;

    do
    {
        temp[i++] = (s8)('0' + (value % 10));
        value /= 10;
    } while (value > 0);

    while (i > 0)
    {
        buffer[j++] = temp[--i];
    }

    buffer[j] = '\0';

    return buffer;
}

/* #############################################################################
 * # [SECTION] Asset Loader
 * #############################################################################
 */
VAST_API u8 vast_asset_load(vast_platform_state *platform_state, vast_platform_memory *memory_region, vast_asset *asset)
{
    vast_platform_api *api = &platform_state->api;

    asset->loaded = 0;
    asset->size = 0;

    if (!api->io_file_size(asset->path, &asset->size) || asset->size < 1)
    {
        api->io_print("[asset] ");
        api->io_print(asset->path);
        api->io_print(": Cannot obtain file size!\n");

        return 0;
    }

    asset->data = (u8 *)vast_memory_allocate(memory_region, asset->size);

    if (!asset->data)
    {
        api->io_print("[asset] ");
        api->io_print(asset->path);
        api->io_print(": Cannot allocate memory for file data!\n");

        asset->size = 0;

        return 0;
    }

    if (!api->io_file_read(asset->path, asset->data, asset->size))
    {
        api->io_print("[asset] ");
        api->io_print(asset->path);
        api->io_print(": Cannot read file into memory!\n");

        asset->data = VAST_NULL;
        asset->size = 0;

        return 0;
    }

    asset->loaded = 1;

    return 1;
}

/* #############################################################################
 * # [SECTION] Asset API
 * #############################################################################
 */
VAST_API vast_asset vast_asset_get(vast_platform_state *platform_state, vast_platform_memory *memory_region, vast_asset_id asset_id)
{
    vast_platform_api *api = &platform_state->api;

    vast_asset *asset;

    VAST_ASSERT(asset_id < VAST_ASSET_ID_COUNT);

    asset = &vast_assets[asset_id];

#ifndef VAST_RELEASE
    /* Check if needs to be hot reloaded */
    {
        u32 current_mod_time = 0;
        api->io_file_mod_signature(asset->path, &current_mod_time);

        if (current_mod_time != asset->last_mod_time)
        {
            asset->changed = 1;
            asset->loaded = 0;
            asset->last_mod_time = current_mod_time;
        }
        else
        {
            asset->changed = 0;
        }
    }
#endif /* VAST_RELEASE */

    if (!asset->loaded && vast_asset_load(platform_state, memory_region, asset))
    {
        s8 size_buf[11];
        s8 mod_buf[11];
        s8 *size_string = vast_assets_u32_to_s8(asset->size, size_buf);
        s8 *mod_signature = vast_assets_u32_to_s8(asset->last_mod_time, mod_buf);

        api->io_print("[asset] \"");
        api->io_print(asset->path);
        api->io_print("\", ");
        api->io_print(size_string);
        api->io_print(" bytes, ");
        api->io_print(mod_signature);
        api->io_print(" mod_signature\n");
    }

    return *asset;
}

#endif /* VAST_ASSETS_H */