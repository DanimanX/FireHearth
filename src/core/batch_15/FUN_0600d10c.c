/* ROM 0x0600D10C */
// @func 0x0600D10C DECOMPILED
#include "sh2.h"

/* Classifies the code returned by FUN_0600d14e: 4..7 are "valid".
 *   v = (s8)FUN_0600d14e(r4, r5);      (bsr before either register is written,
 *                                       so both are forwarded unchanged: this
 *                                       is a pass-through wrapper)
 *   return (v == 4 || v == 5 || v == 6 || v == 7);
 * `exts.b r5,r4` makes the comparison signed 8-bit; the four `cmp/eq #n`
 * tests all jump to one `mov #1,r0` return, the fall-through returns 0.
 * FUN_0600d14e takes r4 and r5, hence the two parameters. */
extern s32 FUN_0600d14e(s32 x, s32 y);

s32 FUN_0600d10c(s32 x, s32 y)
{
    s32 v = (s8)FUN_0600d14e(x, y);

    if (v == 4 || v == 5 || v == 6 || v == 7)
        return 1;
    return 0;
}
