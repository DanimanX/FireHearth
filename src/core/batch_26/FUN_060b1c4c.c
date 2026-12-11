/* ROM 0x060B1C4C */
// @func 0x060B1C4C DECOMPILED
#include "sh2.h"

extern void FUN_060b1c90(void);

/* Folds an angle into 0..180 degrees (the literal halves are 0x00B40000 and
 * 0x005A0000, i.e. 180 and 90 in the 20.12-ish scale used by the trig helpers
 * around FUN_060b1c90) and calls FUN_060b1c90 on the folded value:
 *
 *   if (x < 0) x = -x;                 -- `cmp/pz r4` / `neg r4,r4`
 *   if (x >= 0x00B40000) { neg = 1; x = 0; }            -- `cmp/ge` + `bra`,
 *                                                          r4 = 0 in its delay
 *   else if (x > 0x005A0000) { neg = 1; x = 0x00B40000 - x; }
 *   else neg = 0;                      -- `mov #0,r14`
 *   r = FUN_060b1c90(x);
 *   if (neg) r = -r;
 *   return r;
 *
 * `neg` is r14: it is set to 1 in the `bf/s` delay slot, so both the
 * "x >= 180" and the "x > 90" branches keep it, and only the remaining case
 * clears it. */
#define FN_060B1C90 ((s32 (*)(s32))(void *)FUN_060b1c90)

s32 FUN_060b1c4c(s32 x)
{
    s32 neg;
    s32 r;

    if (x < 0)
        x = -x;
    if (x >= 0x00B40000) {
        neg = 1;
        x = 0;
    } else if (x > 0x005A0000) {
        neg = 1;
        x = 0x00B40000 - x;
    } else {
        neg = 0;
    }
    r = FN_060B1C90(x);
    if (neg)
        r = -r;
    return r;
}
