/* ROM 0x06007BB4 */
// @func 0x06007BB4 DECOMPILED
#include "sh2.h"

/* Exchange the halfword at 0x0608F0A4: r5 = address, r0 = old value, new value
 * (low half of r4) stored in the delay slot of `rts`. `mov.w @r5,r0` sign
 * extends, so the previous value is returned as s32. */
#define G_0608F0A4 (*(volatile s16 *)0x0608F0A4)

s32 FUN_06007bb4(s16 value)
{
    s16 old = G_0608F0A4;

    G_0608F0A4 = value;
    return old;
}
