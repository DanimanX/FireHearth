/* ROM 0x06030C1E */
// @func 0x06030C1E DECOMPILED
#include "sh2.h"

extern s32 FUN_06030dd4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 FUN_06030d8a(s32 a, s32 b, s32 c, s32 d);

s32 FUN_06030c1e(s32 arg0, s32 arg1)
{
    s32 local_8;
    s32 local_4;
    s32 loop_index;
    s32 row_count;
    s32 col_offset;
    s32 pixel_offset;
    s32 total_pixels;
    s32 i;

    local_4 = arg0;
    local_8 = arg1;

    if (local_4 >= 0) {
        FUN_06030dd4(0, 0, local_4, -12, 6, 9);
    }

    loop_index = local_8;
    if (loop_index >= 0) {
        loop_index += 3;
    }
    loop_index >>= 2;

    row_count = loop_index;
    if (row_count >= 0) {
        col_offset = 0;
        do {
            FUN_06030d8a(0, 0, col_offset, -12);
            col_offset += 32;
            loop_index++;
        } while (loop_index < row_count);
    }

    total_pixels = row_count << 2;
    pixel_offset = total_pixels << 3;

    if (pixel_offset < local_8) {
        i = total_pixels;
        do {
            FUN_06030d8a(0, 0, pixel_offset, -12);
            pixel_offset += 8;
            total_pixels++;
        } while (total_pixels < local_8);
    }

    return 0;
}
