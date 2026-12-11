/* ROM 0x060558E0 */
// @func 0x060558E0 DECOMPILED
#include "sh2.h"

/* Extracts a signed bitfield from *src_byte.
   value encodes (offset << 8) | width: shifts *src_byte left by offset,
   then arithmetic-right-shifts by (8 - width) and sign-extends the byte. */
s32 FUN_060558e0(u32 value, s8 *src_byte)
{
    u32 left_shift = (value >> 8) & 0xFF;
    u32 width = value & 0xFF;
    s32 val = *src_byte;
    s32 right_shift;

    if (left_shift != 0) {
        do {
            val <<= 1;
            if (--left_shift == 0) {
                break;
            }
            val <<= 1;
        } while (--left_shift != 0);
    }

    right_shift = 8 - width;
    if (right_shift != 0) {
        val = (s8)val;
        do {
            val >>= 1;
            if (--right_shift == 0) {
                break;
            }
            val >>= 1;
        } while (--right_shift != 0);
    }

    return (s8)val;
}
