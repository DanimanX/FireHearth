/* ROM 0x060AE43C */
// @func 0x060AE43C DECOMPILED
#include "sh2.h"

/* Programs the two 16-bit fields at 0x060C3540/0x060C3542 and the word at
 * 0x060C3544 through six identical register inserts.
 *
 * FUN_060563CC is the bit-field insert helper: it takes the value in r0, a
 * specification in r1 (low byte n = field width, high byte m = bit offset)
 * and the register pointer in r2, and performs
 *     *reg = (*reg & ~(((1<<n)-1)<<m)) | ((value & ((1<<n)-1)) << m);
 * The callers all use value = 1 (`mov r5,r0`, r5 = 1), specification 0x0201
 * (n = 1, shift m = 2; word literal at 0x060AE4B8) and pointer 0x060C3568
 * (pool 0x060AE4C0, loaded into r2 in every `jsr` delay slot).  The r4 that
 * is pre-loaded with 0x060C3540 (pool 0x060AE4C4) is not an argument: the
 * helper saves/restores r4 and the value is hoisted for the reads that
 * follow each call.
 *
 * The interleaved read-modify-writes, in ROM order:
 *   *(u16 *)0x060C3540 = (*(u16 *)0x060C3540 & 0xFF00) | 3;
 *   *(u16 *)0x060C3540 = (*(u16 *)0x060C3540 & 0x00FF) | 0x0200;
 *   *(u16 *)0x060C3542 = (*(u16 *)0x060C3542 & 0xFF00) | 1;
 *   *(u16 *)0x060C3542 = (*(u16 *)0x060C3542 & 0x00FF);
 *   *(u16 *)0x060C3544 = 4;
 * (0xFF00 in pool 0x060AE4BC, 0x0200 in word literal 0x060AE4BA, the 3/1/4
 * are `or #3`, `mov r5,r0` and `mov #4`).
 *
 * Plain C passes arguments in r4-r6, so the r0/r1/r2 setup of the helper is
 * a codegen loss; the C-level argument order is (value, spec, register). */
extern void FUN_060563cc(u32 value, u32 spec, u32 *reg);

void FUN_060ae43c(void)
{
    u32 *reg = (u32 *)0x060C3568;

    FUN_060563cc(1, 0x0201, reg);
    *(u16 *)0x060C3540 = (u16)((*(u16 *)0x060C3540 & 0xFF00) | 3);

    FUN_060563cc(1, 0x0201, reg);
    *(u16 *)0x060C3540 = (u16)((*(u16 *)0x060C3540 & 0x00FF) | 0x0200);

    FUN_060563cc(1, 0x0201, reg);
    *(u16 *)0x060C3542 = (u16)((*(u16 *)0x060C3542 & 0xFF00) | 1);

    FUN_060563cc(1, 0x0201, reg);
    *(u16 *)0x060C3542 = (u16)(*(u16 *)0x060C3542 & 0x00FF);

    FUN_060563cc(1, 0x0201, reg);
    *(u16 *)0x060C3544 = 4;

    FUN_060563cc(1, 0x0201, reg);
}
