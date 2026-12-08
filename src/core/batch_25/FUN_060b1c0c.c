/* ROM 0x060B1C0C */
// @func 0x060B1C0C DECOMPILED
#include "sh2.h"

extern s32 FUN_060b1c96(u32 a);

/* Folds an angle into [0, 0x5A0000] before the table lookup.  The sign is
 * recorded in r14 (1 when the argument is negative, with `neg r4,r4` giving
 * the magnitude) and the result is negated again afterwards.  Magnitudes of
 * at least 0x00B40000 (`mov.l` literals 0x00B40000 at 0x060B1C40 and
 * 0x005A0000 at 0x060B1C44) collapse to 0; larger-than-0x5A0000 values are
 * reflected as 0x00B40000 - magnitude.  Comparisons are the signed cmp/ge
 * and cmp/gt; FUN_060b1c96() takes the magnitude in r4. */
s32 FUN_060b1c0c(u32 v)
{
    u32 sign = 0;
    u32 m = v;
    s32 r;

    if ((s32)v < 0) {
        sign = 1;
        m = 0 - v;
    }
    if ((s32)m >= 0x00B40000) {
        m = 0;
    } else if ((s32)m > 0x005A0000) {
        m = 0x00B40000 - m;
    }
    r = FUN_060b1c96(m);
    if (sign != 0)
        r = -r;
    return r;
}
