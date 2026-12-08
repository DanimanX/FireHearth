/* ROM 0x060B38D4 */
// @func 0x060B38D4 DECOMPILED
#include "sh2.h"

/* Sign-extends the low byte of the argument and folds negatives back into a
 * non-negative result:  v >= 0 ? v : 16 - v  (the listing computes
 * `not v` + 17, which is 16 - v).  The result is zero-extended to a word by
 * the `extu.w` in the rts delay slot, so the return type is unsigned. */
u16 FUN_060b38d4(u32 value)
{
    s32 v = (s8)value;

    if (v < 0)
        v = 16 - v;
    return (u16)v;
}
