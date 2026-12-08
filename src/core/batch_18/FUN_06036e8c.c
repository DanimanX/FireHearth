/* ROM 0x06036E8C */
// @func 0x06036E8C DECOMPILED
#include "sh2.h"

extern u32 FUN_060b4814(u32 a);
extern u32 FUN_060b48c4(u32 a);
extern void FUN_060b4ae8(u32 a, u32 *p0, u32 *p1, u32 *p2);
extern void FUN_060b4954(u32 a);
extern u32 FUN_06006664(u32 size, u16 bucket);
extern void FUN_06042e00(void);
extern void FUN_06042e04(void);
extern void FUN_060b4bb6(u32 a, u32 b, u32 c, u32 d);

/* Inserts record `b` of the size computed from the descriptor returned by
 * FUN_060b4814 / FUN_060b48c4.  `b` is spilled to sp+12 on entry.
 *
 *   0x06036E9A  jsr @FUN_060b4814  with r4 still the first argument (a);
 *               r13 = r0.
 *   0x06036EA2  jsr @FUN_060b48c4  with r4 = r0 in the delay slot; r14 = r0.
 *   0x06036EB4  jsr @FUN_060b4ae8(r14, sp, sp+4, sp+8) -- r7/r6/r5 are built
 *               as sp+8 / sp+4 / sp and r4 = r0 in the delay slot.
 *   0x06036EB8  r2 = *(u32 *)(sp+4) - 1; r3 = *(u32 *)sp; `mul.l r3,r2`
 *               (MACL saved with `sts.l macl,@-r15` at 0x06036E92 and restored
 *               on exit); `sts macl,r2`; r2 += *(u32 *)(sp+8); stored at
 *               sp+16.  Only the low 32 bits of the product are used, so a
 *               plain u32 multiply is equivalent.
 *   0x06036ECA  jsr @FUN_060b4954(r14).
 *   0x06036ED4  jsr @FUN_06006664(r4 = sp+16 value, r5 = the spilled b).
 *               The result replaces r14; when it is 0 the two busy-wait traps
 *               FUN_06042e00 and FUN_06042e04 are entered (they never return).
 *   0x06036EF4  jsr @FUN_060b4bb6(r13, 0, r14, -1) -- `mov #-1,r7`,
 *               `mov r14,r6`, `mov #0,r5`, `mov r13,r4`.
 *   r0 = r14 (`mov r14,r0`) is the return value. */
u32 FUN_06036e8c(u32 a, u32 b)
{
    u32 r13;
    u32 r14;
    u32 l0;
    u32 l4;
    u32 l8;
    u32 size;

    r13 = FUN_060b4814(a);                  /* r4 = a, untouched */
    r14 = FUN_060b48c4(r13);                /* jsr delay: mov r0,r4 */

    FUN_060b4ae8(r14, &l0, &l4, &l8);       /* r5 = sp, r6 = sp+4, r7 = sp+8 */

    size = (u32)(l0 * (u32)(l4 - 1u)) + l8; /* mul.l r3,r2 / sts macl,r2 */

    FUN_060b4954(r14);

    r14 = FUN_06006664(size, (u16)b);       /* r5 = *(u32 *)(sp+12) */
    if (r14 == 0u) {                        /* tst r14,r14 / bf */
        FUN_06042e00();                     /* endless spin traps */
        FUN_06042e04();
    }

    FUN_060b4bb6(r13, 0, r14, 0xFFFFFFFFu); /* r7 = -1 */
    return r14;                             /* mov r14,r0 */
}
