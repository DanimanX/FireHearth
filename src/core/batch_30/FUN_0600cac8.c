/* ROM 0x0600CAC8 */
// @func 0x0600CAC8 DECOMPILED
#include "sh2.h"

/* Rounds a live address up/down to a boundary and forwards to FUN_0600CA66.
 *   base = FUN_0600C338(*(u32 *)0x060A481C);  (pool 0x0600CBA8)
 *   the `bt/s` delay slot always executes `add r3,r4`, so
 *       t = base + (u16)arg2;
 *   then a three-way switch on arg3 (`mov.l @r15,r0`):
 *     case 0: r5 = (t + 0x1000) & 0xE000;  bias = 0x2000;
 *             (0x0600CBA4 = 0x1000, 0x0600CBB0 = 0x0000E000)
 *     case 1: r5 = (t + 0x2000) & 0xC000;  bias = 0x4000;
 *             (0x0600CBA2 = 0x2000, 0x0600CBAC = 0x0000C000)
 *     case 2: r5 = (t & 0xC000) + 0x2000;  bias = 0x4000;
 *     default: r5 = 0xC000 (bias register r14 is never written - the ROM
 *             would pass the caller's r14 through; there is no defined value,
 *             0 is used here).
 *   `r3 = (u16)r5; r4 = (u16)base; r3 -= r4` then `cmp/pz r3` and
 *   `neg r14,r14`: the bias is negated when (u16)r5 < (u16)base.
 * The tail `bra 0x0600CA66` passes arg1 in r4, the masked value in r5 and
 * the bias in r6 (`mov r14,r6`), with `mov.l @r15+,r14` in the delay slot. */
extern u32 FUN_0600c338(u32 p);
extern void FUN_0600ca66(u32 a, u32 b, u32 c);

void FUN_0600cac8(u32 a, u32 b, u32 c)
{
    u32 base, t, r5, bias;

    base = FUN_0600c338(*(u32 *)0x060A481C);
    t = base + (u16)b;

    switch (c) {
    case 0:
        r5 = (t + 0x1000) & 0xE000;
        bias = 0x2000;
        break;
    case 1:
        r5 = (t + 0x2000) & 0xC000;
        bias = 0x4000;
        break;
    case 2:
        r5 = (t & 0xC000) + 0x2000;
        bias = 0x4000;
        break;
    default:
        /* The ROM leaves r14 untouched on this path (no defined value). */
        r5 = 0xC000;
        bias = 0;
        break;
    }

    if ((s32)((u16)r5 - (u16)t) < 0)
        bias = (u32)-bias;

    FUN_0600ca66(a, r5, bias);
}
