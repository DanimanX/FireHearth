/* ROM 0x0600B432 */
// @func 0x0600B432 DECOMPILED
#include "sh2.h"

/* Zeroes three consecutive 32-bit words at p. The zero is built once in r5 and
 * copied to r6/r7; the last store `mov.l r6,@(8,r4)` sits in the delay slot of
 * `rts`, so all three stores always happen. Only r4 is read, so it is a
 * pointer; the routine returns nothing. */
void FUN_0600b432(u32 *p)
{
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
}
