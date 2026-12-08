/* ROM 0x0601525A */
// @func 0x0601525A DECOMPILED
#include "sh2.h"

extern s32 FUN_060b1b94(u32 a, u32 b, u32 c, u32 d, u32 e);

/* Queries the CD block at 0x00B60000 and converts the reply to a signed
 * offset: the 16-bit signed high half of the result plus 0x4000.  r5 is
 * written before it is read (`mov r4,r5`), so the second incoming register is
 * not a parameter; only r4, r6 and r7 are forwarded.
 * The fifth argument (the original r4) is passed on the stack. */
s32 FUN_0601525a(u32 a0, u32 unused_r5, u32 a2, u32 a3)
{
    u32 r = FUN_060b1b94(0x00B60000, a0, a2, a3, a0);

    return (s16)(r >> 16) + 0x4000;
}
