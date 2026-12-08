/* ROM 0x0601CF8C */
// @func 0x0601CF8C DECOMPILED
#include "sh2.h"

#define G_060BFC68 (*(volatile u16 *)0x060BFC68)
#define G_060A48C6 (*(volatile u16 *)0x060A48C6)

/* Adds the delta to a 16-bit counter and clamps it to [0, 999] (999 is the
 * inline pool word 0x3E7 at 0x0601D04A). Returns 0xFFFFFFFF if the result
 * would go negative, otherwise the new counter value; the value is mirrored
 * to 0x060A48C6 on every successful call. */
u32 FUN_0601cf8c(s16 delta)
{
    s16 v = (s16)(G_060BFC68 + delta);

    if (v < 0)
        return 0xFFFFFFFF;
    if (v >= 999)
        v = 999;
    G_060BFC68 = v;
    G_060A48C6 = v;
    return G_060BFC68;
}
