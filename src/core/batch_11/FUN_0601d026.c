/* ROM 0x0601D026 */
// @func 0x0601d026 DECOMPILED
#include "sh2.h"

/* Stride-10 table in work RAM (byte 1 of each entry is the counter). */
#define G_060BFC4A ((volatile s8 *)0x060BFC4A)
/* Halfword mirror of the last computed value. */
#define G_060A48C8 (*(volatile u16 *)0x060A48C8)

/* Adds a0 to byte 1 of entry a1 and mirrors the signed byte result.
 * The index is truncated with `exts.b` after the *10 multiply, exactly as
 * the original does. */
s32 FUN_0601d026(s32 a0, s32 a1)
{
    volatile s8 *p = G_060BFC4A + (s32)(s8)(a1 * 10);
    s32 v = p[1] + a0;

    p[1] = (s8)v;
    G_060A48C8 = (u16)(s16)(s8)v;
    return (s8)v;
}
