/* ROM 0x060BC054 */
// @func 0x060BC054 DECOMPILED
#include "sh2.h"

/* Argument-swapping forwarder: the listing loads field(+0x1C) of the object in
 * r4 into r5, moves the original r5 into r4, and `jmp`s to FUN_060bc89c (which
 * takes (value, state) in r4/r5).  The two stack spills are codegen noise. */
extern void FUN_060bc89c(u32 value, s32 state);

void FUN_060bc054(u32 *p, u32 value)
{
    FUN_060bc89c(value, (s32)p[7]);
}
