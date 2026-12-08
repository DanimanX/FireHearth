/* ROM 0x060B435C */
// @func 0x060B435C DECOMPILED
#include "sh2.h"

extern void FUN_060b7c68(u32);
extern u32  FUN_060b8184(u32);

/* Two-way dispatch on arg 1. Zero: report reason 0x0504 and return 0.
 * Non-zero: forward the argument with a tail call (jmp, pr restored in the
 * delay slot) and return its result. */
u32 FUN_060b435c(u32 a)
{
    if (a == 0) {
        FUN_060b7c68(0x0504);
        return 0;
    }

    return FUN_060b8184(a);
}
