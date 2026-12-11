/* ROM 0x060A99DC */
// @func 0x060A99DC DECOMPILED
#include "sh2.h"

u16 *FUN_060a99dc(u16 *dest, u16 *src, u32 offset)
{
    u32 hi_offset = offset << 8;
    u32 flags = 0;
    u32 bits = 0;

    for (;;) {
        if (bits == 0) {
            flags = (u32)(*src++) << 16;
            bits = 16;
        }
        bits--;

        if ((s32)flags < 0) {
            u32 word = (u32)(s32)(s16)(*src++);
            flags <<= 1;
            if (word & 0x0000FF00U) {
                word += hi_offset;
            }
            if (word & 0x000000FFU) {
                word += offset;
            }
            *dest++ = (u16)word;
        } else {
            s32 code = (s32)(s16)(*src++);
            u32 count;
            u32 len;
            u16 *back;

            flags <<= 1;
            if (code == 0) {
                break;
            }
            len = (u32)code & 63U;
            count = len + 1U;
            back = (u16 *)((u8 *)dest + (s32)((((u32)(code - (s32)len)) >> 5) | 0xFFFFF800U));
            do {
                *dest++ = *back++;
            } while (--count != 0);
        }
    }

    return dest;
}
