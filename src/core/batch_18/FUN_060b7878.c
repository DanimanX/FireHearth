/* ROM 0x060B7878 */
// @func 0x060B7878 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b26dc(u32 a);
extern u32 FUN_060b273c(void *out);

/* Fills `n` halfwords with the value read from 0x25898000 and validates the
 * count afterwards.
 *
 *   0x060B7882  r14 = 0x25898000 (pool word); the fill loop reads the
 *               halfword from it on every iteration (`mov.w @r14,r2`), so the
 *               register is a hardware address, not a table pointer.
 *   0x060B7888  r4 = FUN_060b26dc(0) -- r4 = 0 in the `jsr` delay slot.  A
 *               non-zero result is returned unchanged (`bra` + `mov r4,r0`).
 *   0x060B78A8  r5 = the spilled second argument, r6 = 0; the loop test
 *               `cmp/ge r13,r6` skips the fill when 0 >= n, and the body
 *               increments r4 first, stores one halfword and advances r5 by 2
 *               in the `bf/s` delay slot -- n stores in total, signed compare.
 *   0x060B78C0  r4 = FUN_060b273c(sp) writes one word to the frame; a
 *               non-zero result is returned, otherwise the word is compared
 *               with n and a mismatch returns -7 (`mov #-7,r4`).
 * NOTE: symbols.txt records 0x54 bytes for this routine, but the code runs to
 * the `rts` at 0x060B78DA; the literal pool at 0x060B78A0 sits inside the
 * recorded extent and 0x060B78CC..0x060B78DE lies beyond it.  The whole
 * routine is transcribed here. */
s32 FUN_060b7878(s32 n, u16 *dst)
{
    u32 v;
    s32 i;
    s32 r;

    r = (s32)FUN_060b26dc(0);               /* mov #0,r4 (jsr delay) */
    if (r != 0)                             /* tst r4,r4 / bt */
        return r;                           /* bra + mov r4,r0 */

    for (i = 0; i < n; i++)                 /* cmp/ge r13,r4 */
        dst[i] = *(volatile u16 *)0x25898000u;

    r = (s32)FUN_060b273c(&v);              /* mov r15,r4 */
    if (r != 0)                             /* tst r4,r4 / bf */
        return r;
    if (v != (u32)n)                        /* cmp/eq r3,r13 */
        return -7;                          /* mov #-7,r4    */
    return 0;                               /* r0 of FUN_060b273c */
}
