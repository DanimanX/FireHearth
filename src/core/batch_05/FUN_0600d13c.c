/* ROM 0x0600D13C */
// @func 0x0600D13C DECOMPILED
#include "sh2.h"

/* Truncates both arguments to their high half and tail-calls FUN_0600d14e
 * (see work/decomp/0600d14e_FUN_0600d14e.c), so the callee's r0 is returned
 * to our caller.  The dead stack spill in the listing (r4/r5 stored to and
 * immediately reloaded from the frame) is a codegen artifact of the original
 * compiler, not a semantic part of the routine. */
extern int FUN_0600d14e(int x, int y);

int FUN_0600d13c(u32 x, u32 y)
{
    return FUN_0600d14e(x & 0xFFFF0000u, y & 0xFFFF0000u);
}
