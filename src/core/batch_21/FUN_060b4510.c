/* ROM 0x060B4510 */
// @func 0x060B4510 DECOMPILED
#include "sh2.h"

/* Re-scans the object at r4 through two virtual methods at offset 0x174 of
 * the dispatch table `*(u32 *)obj` and returns the sum of their results.
 *
 *   tst r14,r14 / bf : obj == 0 -> pool 0x060B45A8 = 0x060B7C68 is called
 *        with the word 0x060B459E = 0x0504 (an error id) and the routine
 *        returns 0 (`bra` + `mov #0,r0`).
 *   word 0x060B45A0 = 0x0800          -> r5 of both method calls
 *   word 0x060B45A2 = 0x0174          -> `mov.l @(r0,r12),r12`; r12 = *obj
 *   call method(obj, 0x0800); `cmp/pl r0 / bt/s` keeps the result in r12 and
 *        returns it unchanged when it is <= 0 (`bra` + `mov r12,r0`).
 *   pool 0x060B45AC = 0x060B8184      -> FUN_0600B8184(obj), then
 *        `mov.l @(4,r4),r4` and two `shlr2` (>> 4)
 *   word 0x060B45A4 = 0x07FF          -> dividend = 0x7FF + ((w >> 4) - 0x800)
 *        (`mov r4,r2 / sub r13,r2 / mov r2,r13`, r13 = 0x800, and
 *         `add r13,r1` in the jsr delay slot)
 *   pool 0x060B45B0 = 0x06055958      -> the signed divide helper; it takes
 *        its divisor in r0 (word 0x060B45A0 = 0x0800) and its dividend in r1,
 *        returning the quotient in r0 (see FUN_060088EA for the convention).
 *        Plain C cannot reach r0/r1, so it is declared with the (divisor,
 *        dividend) order the helper reads, as elsewhere in src/.
 *   r5 = quotient << 11               (`shll8` + `shll2` + `shll`)
 *   then method(obj, that value) again through the same 0x174 slot
 *   (`mov.l @(r0,r2),r3` with r2 = *obj), and `add r0,r12 / mov r12,r0`
 *   returns r12 + the second result.
 * The routine never touches r4-r7 outside these calls; the return is signed. */
extern void FUN_060b7c68(u32 id);
extern u32 FUN_060b8184(u32 obj);
extern s32 FUN_06055958(s32 divisor, s32 dividend); /* quotient */

typedef s32 (*Method)(u8 *obj, u32 v);

s32 FUN_060b4510(u8 *obj)
{
    u32 base;
    s32 acc;
    u32 hi;
    s32 dividend;
    s32 q;

    if (obj == 0) {
        FUN_060b7c68(0x0504);
        return 0;
    }
    base = *(vu32 *)obj;
    acc = (*(Method *)(base + 0x174))(obj, 0x0800u);
    if (acc <= 0)
        return acc;
    hi = *(vu32 *)(FUN_060b8184((u32)obj) + 4);
    hi = hi >> 2;
    hi = hi >> 2;
    dividend = (s32)hi - 0x800;
    q = FUN_06055958(0x0800, (s32)(0x7FFu + (u32)dividend));
    base = *(vu32 *)obj;
    return acc + (*(Method *)(base + 0x174))(obj, (u32)q << 11);
}
