/* ROM 0x0602C84C */
// @func 0x0602C84C DECOMPILED
#include "sh2.h"

/* Probes a free slot and starts a sound/task through it.
 * FUN_060B37A8(out, n) writes a halfword status to *out; FUN_060B2EA2 takes
 * the slot index plus the three bytes and returns a byte status. */
extern u32 FUN_060b37a8(u16 *out, u32 n);
extern u8 FUN_060b2ea2(u32 index, u32 a0, u32 a1, u32 a2);

#define G_0606B8C8 (*(volatile u32 *)0x0606B8C8)

/* Slot allocator around the register block at 0x25A00780 (an A-bus address).
 *
 *   1. bump the counter at 0x0606B8C8;
 *   2. for (i = 1; ; i++) { FUN_060b37a8(&status, i); if (status) break;
 *                           if (!(i+1 < 7)) break; }
 *      -- r14 starts at 1, the test against 7 (`cmp/ge r12,r2`, r12 = 7) sits
 *      after the increment, so bodies run for i = 1..6 and the final i is 7
 *      unless a free slot was found;
 *   3. *(u16 *)(0x25A00780 + i*2) = 0x0100           (pool 0x0602C904,
 *                                                     `mov.w`);
 *   4. if ((u8)FUN_060b2ea2(i, a, b, c) != 0) return -1;
 *      -- r5/r6/r7 are reloaded from the three bytes saved at entry
 *      (`mov.b r0,@(8,r15)`, `@(4,r15)`, `@r15`), `extu.b` each;
 *   5. *(u32 *)(0x0606B8A8 + i*4) = counter;  return counter;
 *      -- the counter is re-read from 0x0606B8C8 for both the store and r0.
 *
 * The fourth incoming register r3 is not an argument: it is overwritten by
 * the 0x25A00780 literal at 0x0602C850 and that literal is what is spilled
 * to the local at sp+12. */
u32 FUN_0602c84c(u8 a, u8 b, u8 c)
{
    u16 status;
    s32 i;

    G_0606B8C8 = G_0606B8C8 + 1;

    for (i = 1; i < 7; i++) {
        FUN_060b37a8(&status, (u32)i);
        if (status != 0)
            break;
    }

    *(volatile u16 *)(0x25A00780u + (u32)(u16)i * 2) = 0x0100u;

    if (FUN_060b2ea2((u32)i, a, b, c) != 0)
        return 0xFFFFFFFFu;

    *(volatile u32 *)(0x0606B8A8u + (u32)(u16)i * 4) = G_0606B8C8;
    return G_0606B8C8;
}
