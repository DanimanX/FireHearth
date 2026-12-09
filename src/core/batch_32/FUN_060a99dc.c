/* ROM 0x060A99DC */
// @func 0x060A99DC DECOMPILED
#include "sh2.h"

#define G_060A9A0C (*(u32 *)0x060A9A0C)
#define G_060A9A10 (*(u32 *)0x060A9A10)
#define G_060A9A14 (*(u32 *)0x060A9A14)

void FUN_060a99dc(u16 *dest, u16 *src)
{
    u32 green_mask = G_060A9A0C;
    u32 sign_extend_mask = G_060A9A10;
    u32 loop_flag = G_060A9A14;
    u32 red_shifted;
    u32 pixel;
    u32 i;
    u32 count;
    u16 word;

    do {
        red_shifted = (u32)(src[0] << 8);
        src++;
        pixel = (u32)src[0];
        src++;

        if (loop_flag & 1) {
            pixel <<= 16;
        }
        pixel <<= 1;

        if (!(loop_flag & 1)) {
            if (pixel & green_mask) {
                pixel += red_shifted;
            }
            if (!(pixel & 0xFF)) {
                pixel += (u32)(src[-2] << 8);
            }
            dest[0] = (u16)pixel;
            dest++;
        } else {
            if (pixel == 0) {
                break;
            }
            count = pixel & 0x3F;
            i = (pixel - count) >> 5;
            count++;
            do {
                word = *(u16 *)(sign_extend_mask + i + dest);
                dest[0] = word;
                dest++;
                i++;
            } while (--count != 0);
        }
    } while (1);
}
