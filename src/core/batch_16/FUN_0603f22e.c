/* ROM 0x0603F22E */
// @func 0x0603F22E DECOMPILED
#include "sh2.h"

/* FUN_06055cf4 is the SDK's byte-copy helper with a non-standard register
 * convention: r1 = destination, r2 = source, r0 = count (see its listing:
 * `mov.b @r2+,r0` / `mov.b r0,@r1` / `cmp/eq #0,r0`).  The call here sets
 * r4 = r15, r1 = r15, r2 = 0x060A95DC and r0 = 116. */
extern void FUN_06055cf4(u32 *dst, u32 src, u32 len);
extern s32 FUN_0601dbae(u32);

/* Counts how many of the 58 halfwords copied from 0x060A95DC are accepted by
 * FUN_0601dbae, then publishes the count and its half.
 *   pool[0x0603F2C0] = 0x060A95DC  source of the 116-byte copy
 *   pool[0x0603F2C4] = 0x06055CF4  the copy helper (r1/r2/r0 convention)
 *   pool[0x0603F2CC] = 0x0601DBAE  per-entry test
 *   pool[0x0603F2C8] = 0x060A4D1A  running count, cleared in the `bt/s` delay
 *                                  slot before the loop
 *   r14 walks from the buffer base to base + 116 in steps of 2 (`add #2,r14`
 *   in the `bf/s` delay slot, so it also runs on the exit iteration), calling
 *   the test with `mov.w @r14,r4` on each entry.
 *   pool[0x0603F2A4] = 0x060A4D18  receives count/2 (`cmp/gt` / `addc` /
 *                                  `shar` is the signed halving idiom; the
 *                                  count is zero-extended, so it is `>> 1`)
 *   pool[0x0603F2D0] = 0x060A4D16  receives the count itself
 * r0 is not set for a return, so the routine is void. */
#define G_060A4D16 (*(u16 *)0x060A4D16)
#define G_060A4D18 (*(u16 *)0x060A4D18)
#define G_060A4D1A (*(u16 *)0x060A4D1A)

void FUN_0603f22e(void)
{
    u8 buf[116];
    u32 i;
    u16 count;

    FUN_06055cf4((u32 *)buf, 0x060A95DC, 116);

    G_060A4D1A = 0;
    for (i = 0; i < 116; i += 2) {
        if (FUN_0601dbae(sh2_rd16((u32)buf + i)) == 1)
            G_060A4D1A = (u16)(G_060A4D1A + 1);
    }

    count = G_060A4D1A;
    G_060A4D18 = (u16)(count >> 1);
    G_060A4D16 = count;
}
