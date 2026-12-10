/* ROM 0x06055D2C */
// @func 0x06055D2C DECOMPILED
#include "sh2.h"

/* SHC runtime string comparison helper (strcmp).
 * When both input pointers are 4-byte aligned, delegates to the word-aligned
 * comparison routine FUN_06056438; otherwise compares signed bytes in an
 * unrolled loop and returns the difference of the first mismatching bytes. */
extern s32 FUN_06056438(const s8 *s1, const s8 *s2);

s32 FUN_06055d2c(const s8 *s1, const s8 *s2)
{
    s32 c1;
    s32 c2;

    if ((((u32)s1 | (u32)s2) & 3) == 0) {
        return FUN_06056438(s1, s2);
    }

    for (;;) {
        c1 = *s1++;
        c2 = *s2++;
        if (c1 == 0 || c1 != c2) {
            return c1 - c2;
        }
    }
}
