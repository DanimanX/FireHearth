/* ROM 0x0602925E */
// @func 0x0602925E DECOMPILED
#include "sh2.h"

extern void FUN_0602a06e(u32 a, u32 b);

#define G_0609CCD0 (*(volatile u16 *)0x0609CCD0)
#define G_0609CCE0 (*(volatile u16 *)0x0609CCE0)
#define G_0609C1E4 (*(volatile u16 *)0x0609C1E4)
#define G_060A16E0 (*(volatile u8 *)0x060A16E0)

/* Advances a counter by a per-step delta and clamps it into 0..31.
 *
 * The whole body is skipped while the halfword at 0x0609CCD0 is zero. The
 * counter at 0x0609CCE0 is reported to FUN_0602a06e first (r4 = byte at
 * 0x060A16E0, r5 = counter), then incremented by the halfword at 0x0609C1E4
 * (both halves are read with `mov.w`, i.e. sign-extended). If the sum is
 * negative the counter and the step are both zeroed and the call is repeated
 * with 32; if it exceeds 31 the counter is pinned to 31 and the step cleared.
 *
 * The two clamp exits are a `bt/s` (negative, with `mov #0,r4` in its delay
 * slot so r4 is already 0 for both stores) and a `cmp/gt` against 31; both
 * tail-call or fall through to `rts` after restoring r14. */
void FUN_0602925e(void)
{
    s16 v;

    if (G_0609CCD0 == 0)
        return;

    FUN_0602a06e(G_060A16E0, G_0609CCE0);

    G_0609CCE0 = (u16)(G_0609CCE0 + G_0609C1E4);

    v = (s16)G_0609CCE0;
    if (v < 0) {
        G_0609CCE0 = 0;
        G_0609C1E4 = 0;
        FUN_0602a06e(G_060A16E0, 32);
    } else if (v > 31) {
        G_0609CCE0 = 31;
        G_0609C1E4 = 0;
    }
}
