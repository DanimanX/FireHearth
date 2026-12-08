/* ROM 0x06030EA2 */
// @func 0x06030EA2 DECOMPILED
#include "sh2.h"

/* Mirrors the three 16-bit pairs of 0x060A48E0/0x060A48E4/0x060A48E8 into
 * 0x060A49A4/0x060A49A0/0x060A49A8, then writes 2 to 0x060A499E and 0 to
 * 0x060A499C.
 *
 * Evidence (pool literals from the listing, paired load -> store order):
 *   0x060A48E4 -> 0x060A49A0, 0x060A48E6 -> 0x060A49A2
 *   0x060A48E0 -> 0x060A49A4, 0x060A48E2 -> 0x060A49A6
 *   0x060A48E8 -> 0x060A49A8, 0x060A48EA -> 0x060A49AA
 *   (`mov.w @r4` / `mov.w r3,@r2`, then `mov.w @(2,r4)` / `mov.w r0,@r1`)
 *   `mov #2,r3` / `mov.w r3,@r0` with pool 0x06030F34 = 0x060A499E, and the
 *   final `mov.w r2,@r3` (r2 = 0, pool 0x06030F38 = 0x060A499C) sits in the
 *   `rts` delay slot. */

#define G_060A48E0 (*(volatile u16 *)0x060A48E0)
#define G_060A48E2 (*(volatile u16 *)0x060A48E2)
#define G_060A48E4 (*(volatile u16 *)0x060A48E4)
#define G_060A48E6 (*(volatile u16 *)0x060A48E6)
#define G_060A48E8 (*(volatile u16 *)0x060A48E8)
#define G_060A48EA (*(volatile u16 *)0x060A48EA)
#define G_060A499C (*(volatile u16 *)0x060A499C)
#define G_060A499E (*(volatile u16 *)0x060A499E)
#define G_060A49A0 (*(volatile u16 *)0x060A49A0)
#define G_060A49A2 (*(volatile u16 *)0x060A49A2)
#define G_060A49A4 (*(volatile u16 *)0x060A49A4)
#define G_060A49A6 (*(volatile u16 *)0x060A49A6)
#define G_060A49A8 (*(volatile u16 *)0x060A49A8)
#define G_060A49AA (*(volatile u16 *)0x060A49AA)

void FUN_06030ea2(void)
{
    G_060A49A0 = G_060A48E4;
    G_060A49A2 = G_060A48E6;
    G_060A49A4 = G_060A48E0;
    G_060A49A6 = G_060A48E2;
    G_060A49A8 = G_060A48E8;
    G_060A49AA = G_060A48EA;
    G_060A499E = 2;
    G_060A499C = 0;
}
