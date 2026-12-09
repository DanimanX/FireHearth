/* ROM 0x0604960E */
// @func 0x0604960E DECOMPILED
#include "sh2.h"

#define G_060A481C (*(u32 *)0x060A481C)

extern void FUN_060b1ba8(u32, u32);
extern u32 FUN_060b1e28(u32, u32);

/* Computes absolute differences between two pairs of values and calls helper functions. */
void FUN_0604960e(u32 *params)
{
    u32 *work_ram = (u32 *)G_060A481C;
    u32 diff_a = params[2] - work_ram[7];
    u32 diff_b = params[3] - work_ram[8];
    u32 abs_a, abs_b;
    u32 result;

    if ((s32)diff_a >= 0) {
        abs_a = diff_a;
    } else {
        abs_a = -diff_a;
    }

    if ((s32)diff_b >= 0) {
        abs_b = diff_b;
    } else {
        abs_b = -diff_b;
    }

    if ((s32)abs_a > (s32)abs_b) {
        FUN_060b1ba8(abs_b, abs_a);
        result = FUN_060b1e28(0x00010000, 0);
    } else {
        FUN_060b1ba8(abs_a, abs_b);
        result = FUN_060b1e28(0x00010000, 0);
    }
}
