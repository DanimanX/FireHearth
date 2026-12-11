/* Translation unit tu_060b1c90 (0x060B1C90..0x060B1E28, 408 bytes) */
#include "sh2.h"

#define TBL_060B1CBC 0x060B1CBCu   /* pairs of 16-bit words, 4 bytes/entry */

/* Truncated entry. The 6 bytes listed for this symbol are
 *
 *     060B1C90  mov.l  @(pool),r2    ; r2 = 0x005A0000
 *     060B1C92  neg    r4,r4
 *     060B1C94  add    r2,r4         ; r4 = 0x005A0000 - r4
 *
 * and the extent ends exactly there: no `rts`, no branch. Execution falls
 * through into FUN_060b1c96 (0x060B1C96, 0x20 bytes), which consumes the value
 * just built in r4 and does the real work - a reciprocal-table interpolation
 * between the halfword tables at 0x060B1CBC and 0x060B1CBE (see
 * work/decomp/060b1c96_FUN_060b1c96.c). symbols.txt therefore split one
 * routine across two entries.
 *
 * The subtraction below is all these bytes compute; the `return` stands for the
 * extent boundary (where control leaves this symbol), it is not an instruction
 * in the ROM - hence NON_MATCHING. The rest of the routine belongs to
 * FUN_060b1c96 and is not duplicated here. */
/* @func 0x060B1C90 NON_MATCHING */
s32 FUN_060b1c90(s32 value)
{
    return (s32)0x005A0000 - value;
}

/* Fixed-point scaling table. The argument is split in halves (`swap.w` +
 * `extu.w`): the high half selects an entry, the low half is the fraction.
 * Entry i = { mul at +0, off at +2 }; the result is
 *     off + ((mul * (arg & 0xFFFF)) >> 16)
 * with the multiply done as an unsigned 16x16 (mul.w/mulu.w) and the high
 * half of the product taken. macl is saved and restored around the work. */
/* @func 0x060B1C96 DECOMPILED */
u32 FUN_060b1c96(u32 v)
{
    u16 i = (u16)(v >> 16);
    u16 mul = *(const u16 *)(TBL_060B1CBC + ((u32)i << 2));
    u16 off = *(const u16 *)(TBL_060B1CBC + 2 + ((u32)i << 2));

    return (u32)off + (((u32)mul * (u16)v) >> 16);
}
