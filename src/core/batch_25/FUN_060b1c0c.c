/* ROM 0x060B1C0C */
// @func 0x060B1C0C DECOMPILED
#include "sh2.h"

extern void FUN_060b1c96(void);

#define FN_060B1C96 ((s32 (*)(s32))(void *)FUN_060b1c96)

/* Folds an angle into [0, 0x5A0000] before the table lookup.  The sign is
 * recorded in r14 (1 when the argument is negative, with `neg r4,r4` giving
 * the magnitude) and the result is negated again afterwards.  Magnitudes of
 * at least 0x00B40000 (`mov.l` literals 0x00B40000 at 0x060B1C40 and
 * 0x005A0000 at 0x060B1C44) collapse to 0; larger-than-0x5A0000 values are
 * reflected as 0x00B40000 - magnitude.  Comparisons are the signed cmp/ge
 * and cmp/gt; FUN_060b1c96() takes the magnitude in r4. */
s32 FUN_060b1c0c(s32 v)
{
    s32 sign = 0;
    s32 r;

    if (v < 0) {
        sign = 1;
        v = -v;
    }
    if (v >= 0x00B40000) {
        v = 0;
    } else if (v > 0x005A0000) {
        v = 0x00B40000 - v;
    }
    r = FN_060B1C96(v);
    if (sign != 0)
        r = -r;
    return r;
}
