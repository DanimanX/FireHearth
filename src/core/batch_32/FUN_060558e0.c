/* ROM 0x060558E0 */
// @func 0x060558E0 DECOMPILED
#include "sh2.h"

/* Swaps bytes of a 16-bit value, then sign-extends the low byte of a
   source byte through a variable number of arithmetic right shifts
   determined by the high byte of the swapped value. */
s32 FUN_060558e0(u16 value, u8 *src_byte)
{
    u16 swapped = ((value >> 8) & 0xFF) | ((value & 0xFF) << 8);
    u8 byte_val = *src_byte;
    s32 result;
    s32 shift_count;

    /* Shift byte_val left by (swapped & 0xFF) times */
    shift_count = swapped & 0xFF;
    while (shift_count != 0) {
        byte_val <<= 1;
        shift_count--;
    }

    /* Arithmetic right shift by (8 - (swapped & 0xFF)) times */
    shift_count = 8 - (swapped & 0xFF);
    while (shift_count != 0) {
        result = (s8)(s8)byte_val;
        byte_val = result >> 1;
        shift_count--;
    }

    /* Sign-extend the resulting byte */
    result = (s8)(s8)byte_val;

    return result;
}
