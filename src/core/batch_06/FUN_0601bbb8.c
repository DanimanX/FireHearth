/* ROM 0x0601BBB8 */
// @func 0x0601BBB8 DECOMPILED
#include "sh2.h"

/* symbols.txt records 0x16 bytes, but the `bt` at 0x0601BBBC targets
 * 0x0601BBDC and the `bra` at 0x0601BBBE targets 0x0601BBE4, both past that
 * size: the recorded extent is short, and 0x0601BBC2..0x0601BBDB is a dead
 * 32-bit literal pool (0x0605C738, 0x0605C73A, 0x0605C744, 0x0600BFD6,
 * 0x00008000, ...) that the unconditional branch skips. Body below comes
 * from the full disassembly 0x0601BBB8..0x0601BBE6.
 *
 * Pointer a0: +0x2C and +0x28 are signed longs. If the +0x2C value is
 * negative it wins into +0x28; otherwise a positive +0x28 is copied back
 * into +0x2C (a two-way clamp). */
void FUN_0601bbb8(s32 *a0)
{
    s32 v = a0[11];             /* +0x2C: mov.l @(44,r4),r5 */

    if (v < 0) {                /* cmp/pz + bt 0x0601BBDC */
        a0[10] = v;             /* +0x28, store in the bra delay slot */
        return;
    }
    v = a0[10];                 /* +0x28 */
    if (v > 0)                  /* cmp/pl + bf 0x0601BBE4 */
        a0[11] = v;             /* +0x2C */
}
