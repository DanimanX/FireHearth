/* ROM 0x060B1C90 */
// @func 0x060B1C90 NON_MATCHING
#include "sh2.h"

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
s32 FUN_060b1c90(s32 value)
{
    return (s32)0x005A0000 - value;
}
