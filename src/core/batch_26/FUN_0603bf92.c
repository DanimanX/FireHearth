/* ROM 0x0603BF92 */
// @func 0x0603BF92 DECOMPILED
#include "sh2.h"

/* Advances six halfword coordinates by 16, or latches the state word instead
 * once the first coordinate has reached 32:
 *
 *   if (*(s16 *)0x060A4D36 >= 32) {      -- `cmp/ge r2,r3` with r2 = 32
 *       *(u16 *)0x060A4CF4 = 6;          -- store in the `bra` delay slot
 *       return;
 *   }
 *   *(u16 *)0x060A4D2C += 16;            -- each step is
 *   *(u16 *)0x060A4D30 += 16;               `mov.w @r5,rX / add #16,rX /
 *   *(u16 *)0x060A4D32 += 16;               mov.w rX,@r5`
 *   *(u16 *)0x060A4D36 += 16;
 *   *(u16 *)0x060A4D3A += 16;
 *   *(u16 *)0x060A4D3E += 16;
 *
 * 0x060A4D36 is read twice (the test and the update), as the two separate
 * pool loads at 0x0603C050/0x0603C04C show. */
#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4)
#define G_060A4D2C (*(volatile u16 *)0x060A4D2C)
#define G_060A4D30 (*(volatile u16 *)0x060A4D30)
#define G_060A4D32 (*(volatile u16 *)0x060A4D32)
#define G_060A4D36 (*(volatile u16 *)0x060A4D36)
#define G_060A4D3A (*(volatile u16 *)0x060A4D3A)
#define G_060A4D3E (*(volatile u16 *)0x060A4D3E)

void FUN_0603bf92(void)
{
    if ((s16)G_060A4D36 >= 32) {
        G_060A4CF4 = 6;
        return;
    }
    G_060A4D2C += 16;
    G_060A4D30 += 16;
    G_060A4D32 += 16;
    G_060A4D36 += 16;
    G_060A4D3A += 16;
    G_060A4D3E += 16;
}
