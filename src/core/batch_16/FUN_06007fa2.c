/* ROM 0x06007FA2 */
// @func 0x06007FA2 DECOMPILED
#include "sh2.h"

extern u32 FUN_06007cf4(u32, u32, u32, u32);
extern void FUN_06055f78(u32, u32, u32);

/* Body reached from the switch dispatch tables (its address appears as a
 * 32-bit table entry at 0x0600F500, 0x0600F658, 0x060112D8, ...), i.e. it is
 * entered with r4 and r5 live.  The two sibling blocks at 0x06007FAE and
 * 0x06007FBA are the same code with `mov #1,r5` / `mov #2,r5` ahead of the
 * common part, and no table references them, so the live entry is the one
 * that sets r5 = 0.
 *
 * Register flow from 0x06007FC6 on:
 *   r7 = r6 = incoming r5                       (4th argument)
 *   [sp+0]=r4  [sp+8]=r5(=0)  [sp+4]=r6(=r5)    prologue spills
 *   r14 = [sp+0] = r4, r6 = [sp+8] = 0, r5 = r14
 *   bsr FUN_06007cf4 with the delay slot setting r4 = *r14
 *   r13 = r0, r6 = mov.w 0x0600808A (= 0x011C), r5 = r14 + 20, r4 = r0 + 20
 *   jsr FUN_06055f78, delay slot `add #20,r4`
 *   r0 = r13
 *
 * Symbol size note: tools report 0x42 bytes (up to 0x06007FE4), which cuts the
 * body in half; execution falls through to the `rts` at 0x06007FF8, so the
 * whole block through 0x06007FFA is transcribed here. */
u32 FUN_06007fa2(u32 a, u32 b)
{
    u32 r;

    r = FUN_06007cf4(*(u32 *)a, a, 0, b);
    FUN_06055f78(r + 20, a + 20, (u32)sh2_rd16(0x0600808A));
    return r;
}
