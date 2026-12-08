/* ROM 0x0601D082 */
// @func 0x0601d082 DECOMPILED
#include "sh2.h"

/* Stride-10 table in work RAM (byte 3 of each entry is the counter). */
#define G_060BFC4A ((volatile s8 *)0x060BFC4A)
/* Halfword mirror of the last computed value. */
#define G_060A48CC (*(volatile u16 *)0x060A48CC)

/* Twin of FUN_0601d026 for byte 3 of the entry; index also truncated with
 * `exts.b` after the *10 multiply. */
s32 FUN_0601d082(s32 a0, s32 a1)
{
    volatile s8 *p = G_060BFC4A + (s32)(s8)(a1 * 10);
    s32 v = p[3] + a0;

    p[3] = (s8)v;
    G_060A48CC = (u16)(s16)(s8)v;
    return (s8)v;
}
