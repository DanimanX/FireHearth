/* ROM 0x0601B1D6 */
// @func 0x0601b1d6 DECOMPILED
#include "sh2.h"

/* Byte state cell in work RAM; meaning unknown. */
#define G_0609AC3B (*(volatile s8 *)0x0609AC3B)

/* The original loads the cell once (sign-extended) and compares against -1
 * and -2, i.e. against the bytes 0xFF and 0xFE. Anything else is normalised
 * to 1. Returns 0 only for 0xFF. */
s32 FUN_0601b1d6(void)
{
    s32 v = G_0609AC3B;

    if (v == -1) {
        return 0;
    }
    if (v == -2) {
        return 1;
    }
    G_0609AC3B = 1;
    return 1;
}
