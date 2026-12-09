#ifndef VAST_ASSETS_H
#define VAST_ASSETS_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h"          /* Basic types (u8, u32, ...)    */
#include "vast.h"                /* Platform memory struct        */
#include "vast_string_builder.h" /* String printing               */

/* #############################################################################
 * # [SECTION] Structs and Types
 * #############################################################################
 */
typedef struct vast_asset
{
    s8 *path;
    u32 size;
    u8 *data;

} vast_asset;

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

    if (!api->io_file_size(asset->path, &asset->size) || asset->size < 1)
    {
        api->io_print("[asset] ");
        api->io_print(asset->path);
        api->io_print(": Cannot obtain file size!\n");

        return 0;
    }

    /* TODO(nickscha): + 1 unsafe! */
    asset->data = (u8 *)vast_memory_allocate(memory_region, asset->size + 1);

    if (!asset->data)
    {
        api->io_print("[asset] ");
        api->io_print(asset->path);
        api->io_print(": Cannot allocate memory for file data!\n");

        return 0;
    }

    if (!api->io_file_read(asset->path, asset->data, asset->size))
    {
        api->io_print("[asset] ");
        api->io_print(asset->path);
        api->io_print(": Cannot read file into memory!\n");

        return 0;
    }

    return 1;
}

/* #############################################################################
 * # [SECTION] Asset API
 * #############################################################################
 */
VAST_API vast_asset vast_assets_get(vast_platform_state *platform_state, vast_platform_memory *memory_region, s8 *path)
{
    vast_platform_api *api = &platform_state->api;

    vast_asset asset = {0};
    asset.path = path;

    if (vast_asset_load(platform_state, memory_region, &asset))
    {
        s8 buffer[11];
        s8 *size_string = vast_assets_u32_to_s8(asset.size, buffer);

        api->io_print("[asset] \"");
        api->io_print(asset.path);
        api->io_print("\", ");
        api->io_print(size_string);
        api->io_print(" bytes\n");
    }

    return asset;
}

#endif /* VAST_ASSETS_H */