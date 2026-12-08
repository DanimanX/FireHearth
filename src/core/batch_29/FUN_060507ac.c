/* ROM 0x060507AC */
// @func 0x060507AC DECOMPILED
#include "sh2.h"

/* Sets bit 15 of `count` consecutive halfwords in the palette/work array
 * selected by (arg1, arg2), then marks the block dirty.
 *
 * Evidence:
 *   All three arguments are spilled to the 12-byte frame; arg1 is scaled by
 *   16 (`shll2` twice) and added to arg2 (`add r3,r4` in the jsr delay slot),
 *   i.e. the index is `arg1 * 16 + arg2`.
 *   pool 0x0605084C = 0x06007BA2 -> FUN_06007ba2(index): that helper returns
 *   0x0608F0A8 + index*2 (`mov r4,r0`, `shll r0`, `add r3,r0`), a halfword
 *   pointer.
 *   The mask comes from pool 0x06050850 = 0x00008000 and the store is the
 *   `mov.w @r5,r2` / `or r4,r2` / `mov.w r2,@r5` triple with r5 advanced by 2
 *   (`add r5,r2` is `mov r5,r0` above; the increment is in the loop tail).
 *   The loop counter at sp+0 is decremented and re-stored before the test
 *   (`add #-1,r3` / `mov.l r3,@r15` / `add #1,r3` / `tst r3,r3`), so it runs
 *   exactly as many times as the value passed in, testing the saved copy.
 *   pool 0x06050854 = 0x06007BB4 -> FUN_06007bb4(1) (r4 = 1 in the jsr delay
 *   slot) returns the previous halfword, which is discarded.
 *   pool 0x06050858 = 0x06007BAC -> FUN_06007bac() is a tail call (`jmp @r2`,
 *   pr restored in the delay slot). */
extern u16 *FUN_06007ba2(u32 index);
extern u16 FUN_06007bb4(u16 value);
extern void FUN_06007bac(void);

void FUN_060507ac(u32 a, u32 b, s32 count)
{
    u16 *p = FUN_06007ba2(a * 16 + b);

    while (count != 0) {
        count -= 1;
        *p = (u16)(*p | 0x8000);
        p++;
    }

    FUN_06007bb4(1);
    FUN_06007bac();
}
