/* ROM 0x060B26DC */
// @func 0x060B26DC DECOMPILED
#include "sh2.h"

extern u32 FUN_060b79c4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void FUN_060b273c(u32 *buf);
extern void FUN_060b7828(u32 arg0);

#define G_060B2726 (*(u16 *)0x060B2726)

/* Calls FUN_060b79c4 with a mode derived from the argument, optionally
   post-processes the result, then calls FUN_060b7828 with the result. */
u32 FUN_060b26dc(u32 arg0)
{
    u32 result;
    u32 mode;
    u32 saved_r14;
    u32 saved_pr;

    saved_r14 = 0;
    saved_pr = 0;

    if (arg0 == 1) {
        mode = 2;
    } else {
        mode = G_060B2726;
    }

    result = FUN_060b79c4(arg0, 0, 0, 0, 0, 0);

    if (arg0 == 1) {
        /* skip post-processing */
    } else if (result == 0) {
        /* skip post-processing */
    } else if (((u16)(result & 0xFFFF) & 128) == 0) {
        result = (u32)(s32)-4;
    }

    if (result != 0) {
        FUN_060b273c(&arg0);
    }

    FUN_060b7828(0xFFFD);

    return result;
}
