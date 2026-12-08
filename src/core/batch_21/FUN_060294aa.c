/* ROM 0x060294AA */
// @func 0x060294AA DECOMPILED
#include "sh2.h"

/* Per-frame clamp of a pair of 32-bit limits held in work RAM.
 *
 *   pool 0x060296C0 = 0x0609CCD2  (byte flag)
 *        if set: clear it and zero the two words of the block at 0x060A1458
 *        (`mov.l r5,@(4,r14)` then `mov.l r5,@r14`, r5 = 0)
 *   pool 0x060296C4 = 0x060A1458  (the 8-word block below)
 *   pool 0x060296C8 = 0x060198D4  (called with no arguments)
 *
 *   r4 = block[0] + block[2]            (mov.l @(8,r14),r3 / add r3,r4)
 *   r5 = block[6]                       (delay slot of the bt/s)
 *   cmp/gt block[4],r4 / bt/s          -> if r4 <= block[4], r4 = block[4]
 *   cmp/ge r5,r4 / bf/s                -> if r4 >= r5, r4 = r5
 *   r3 = block[3]                       (delay slot of the bf/s)
 *   r5 = block[1] + r3
 *   cmp/gt block[5],r5                 -> if r5 <= block[5], r5 = block[5]
 *   r6 = block[7]
 *   cmp/ge r6,r5 / bf/s                -> if r5 >= r6, r5 = r6
 *   `mov.l r4,@r14` is the delay slot, so block[0] = r4 unconditionally;
 *   then block[1] = r5.
 *
 * Finally the two-word value at 0x060A147C is copied to 0x060A14B4 (+8 of
 * pool 0x060296CC = 0x060A14AC) and to 0x060A14AC itself (pool
 * 0x060296D0 = 0x060A147C), destination +0x10 in both cases.
 * All comparisons are signed (`cmp/gt`, `cmp/ge`); r0 is unused. */
extern void FUN_060198d4(void);

#define G_0609CCD2 (*(vu8 *)0x0609CCD2)
#define G_060A1458 ((s32 *)0x060A1458)
#define G_060A147C ((vu32 *)0x060A147C)
#define G_060A14AC 0x060A14ACu

void FUN_060294aa(void)
{
    s32 *g = G_060A1458;
    s32 r4;
    s32 r5;
    s32 r6;
    s32 r3;

    if (G_0609CCD2 != 0) {
        G_0609CCD2 = 0;
        g[1] = 0;
        g[0] = 0;
    }
    FUN_060198d4();
    r4 = g[0] + g[2];
    r5 = g[6];
    if (!(r4 > g[4]))
        r4 = g[4];
    if (r4 >= r5)
        r4 = r5;
    r3 = g[3];
    r5 = g[1];
    r6 = g[5];
    r5 = r5 + r3;
    if (!(r5 > r6))
        r5 = r6;
    r6 = g[7];
    if (r5 >= r6)
        r5 = r6;
    g[0] = r4;
    g[1] = r5;

    *(vu32 *)(G_060A14AC + 8) = G_060A147C[0];
    *(vu32 *)(G_060A14AC + 12) = G_060A147C[1];
    *(vu32 *)G_060A14AC = G_060A147C[0];
    *(vu32 *)(G_060A14AC + 4) = G_060A147C[1];
}
