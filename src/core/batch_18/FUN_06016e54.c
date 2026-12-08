/* ROM 0x06016E54 */
// @func 0x06016E54 DECOMPILED
#include "sh2.h"

extern u32 FUN_0600d17e(s32 a0);

/* Tests whether one of four word pairs taken from the table at 0x0609AB14
 * shares any of its four selector nibbles with the value looked up through
 * FUN_0600d17e.
 *
 * `exts.b r4,r0` at 0x06016E56 makes the selector a signed byte, then
 * `cmp/eq #0..#3` picks the pair (table offsets from 0x0609AB14):
 *   0 -> r13 = @0,  r14 = @8      (both loads are in branch delay slots)
 *   1 -> r13 = @12, r14 = @20
 *   2 -> r13 = @8,  r14 = @20
 *   3 -> r13 = @0,  r14 = @12
 * The two words must both have bit 15 set (`mov.l 0x00008000,r4` / `tst`),
 * otherwise 0 is returned.  Then r4 = (s8)(u8)r5 (the second argument is
 * stored with `mov.b` and reloaded with `mov.b`, so only its low byte
 * matters) and r0 = FUN_0600d17e(r4), zero-extended by `extu.w`.
 * The mask is ((r13 >> 24) & 15) | ((r14 >> 24) & 15) -- `shlr16` then
 * `shlr8` then `and #15` on each word -- and the result is 1 when it overlaps
 * r0, 0 otherwise (r0 = 1 is loaded in the `bra` delay slot at 0x06016EB8).
 *
 * The default arm of the selector chain lands on the same bit-15 tests at
 * 0x06016E8A with r13/r14 still holding the caller's callee-saved values, so
 * its outcome depends on unrelated register state; that cannot be reproduced
 * in C, and the transcription reports "no match" (r0 = 0) for those inputs,
 * which is also what the tests produce whenever the stale word lacks bit 15. */
#define G_0609AB14_AT(o) (*(u32 *)(0x0609AB14u + (o)))

s32 FUN_06016e54(s32 sel, u32 v)
{
    u32 lo;
    u32 hi;
    u32 r;

    switch ((s8)sel) {
    case 0:
        lo = G_0609AB14_AT(0);
        hi = G_0609AB14_AT(8);
        break;
    case 1:
        lo = G_0609AB14_AT(12);
        hi = G_0609AB14_AT(20);
        break;
    case 2:
        lo = G_0609AB14_AT(8);
        hi = G_0609AB14_AT(20);
        break;
    case 3:
        lo = G_0609AB14_AT(0);
        hi = G_0609AB14_AT(12);
        break;
    default:
        lo = 0;
        hi = 0;
        break;
    }

    if ((lo & 0x8000u) == 0u)               /* tst r4,r3 / bt */
        return 0;
    if ((hi & 0x8000u) == 0u)               /* tst r4,r2 / bt */
        return 0;

    r = FUN_0600d17e((s32)(s8)(u8)v) & 0xFFFFu;   /* extu.w r0,r0 */

    lo = ((lo >> 24) & 15u) | ((hi >> 24) & 15u);
    if ((r & lo) == 0u)                     /* tst r13,r0 / bt */
        return 0;
    return 1;                               /* bra delay: mov #1,r0 */
}
