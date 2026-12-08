/* ROM 0x060B780E */
// @func 0x060B780E DECOMPILED
#include "sh2.h"

/* Reads the 16-bit cell at 0x25890008 (cache-through alias of 0x05890008, in
 * the A-bus area the repo docs label "CD Block"; only 0x05800000-0x05800FFF is
 * listed there, marked "verify", so the offset is unconfirmed).
 * `mov.w @r0,r0` in the delay slot of `rts` sign extends the halfword into r0.
 * Its counterpart writer is FUN_060b7828. */
#define G_25890008 (*(volatile s16 *)0x25890008)

s32 FUN_060b780e(void)
{
    return G_25890008;
}
