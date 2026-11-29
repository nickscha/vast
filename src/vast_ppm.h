#ifndef VAST_PPM_H
#define VAST_PPM_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h"          /* Basic types (u8, u32, ...)    */
#include "vast.h"                /* Platform memory struct        */
#include "vast_string_builder.h" /* String printing               */

/* #############################################################################
 * # [SECTION] PPM P6 Writer
 * #############################################################################
 */
VAST_API u8 vast_ppm_p6_write(
    vast_platform_state *platform_state,
    vast_platform_memory *memory_region,
    s8 *filename,
    u8 *rgb_data,
    u32 width,
    u32 height)
{
    s8 header_buf[64];
    vast_sb sb;
    u32 row_bytes;
    u32 rgb_bytes;
    u32 total_bytes;
    u8 *file_buf;
    u8 *dst_pixels;
    u32 y;
    u32 i;

    if (!platform_state || !platform_state->api.io_file_write || !rgb_data || width == 0 || height == 0)
    {
        return 0;
    }

    sb.buffer = header_buf;
    sb.size = sizeof(header_buf);
    sb.length = 0;
    sb.buffer[0] = 0;

    vast_sb_s8(&sb, "P6\n");
    vast_sb_i32(&sb, (i32)width);
    vast_sb_s8(&sb, " ");
    vast_sb_i32(&sb, (i32)height);
    vast_sb_s8(&sb, "\n255\n");

    row_bytes = width * 3u;
    rgb_bytes = row_bytes * height;
    total_bytes = sb.length + rgb_bytes;

    file_buf = (u8 *)vast_memory_allocate(memory_region, total_bytes);

    if (!file_buf)
    {
        platform_state->api.io_print("[ppm][error] cannot allocate memory file_buf!\n");
        return 0;
    }

    for (i = 0; i < sb.length; ++i)
    {
        file_buf[i] = (u8)sb.buffer[i];
    }

    dst_pixels = file_buf + sb.length;

    for (y = 0; y < height; ++y)
    {
        u32 src_y = y;
        u8 *src_row = rgb_data + (src_y * row_bytes);
        u8 *dst_row = dst_pixels + (y * row_bytes);

        for (i = 0; i < row_bytes; ++i)
        {
            dst_row[i] = src_row[i];
        }
    }

    platform_state->api.io_file_write((s8 *)filename, file_buf, total_bytes);

    return 1;
}

#endif /* VAST_PPM_H */