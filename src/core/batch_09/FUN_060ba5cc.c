/* ROM 0x060BA5CC */
// @func 0x060BA5CC DECOMPILED
#include "sh2.h"

extern u32 FUN_060ba4dc(u32 h, void *buf, u32 n);

/* Halfword variant of FUN_060ba5b0: width 2, result sign-extended with
 * `mov.w` from the stack local. */
s32 FUN_060ba5cc(u32 h, u32 *out)
{
    s16 val;

    *out = FUN_060ba4dc(h, &val, 2);
    return val;
}
