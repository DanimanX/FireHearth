/* ROM 0x0603BE50 */
// @func 0x0603BE50 DECOMPILED
#include "sh2.h"

/* Either reports completion (writes 6 to 0x060A4CF4) or bumps a block of
 * seven 16-bit counters by +16/-16:
 *
 *   if ((s16)*(u16 *)0x060A4D2A >= 16) {     (`mov #16,r2` / `cmp/ge`
 *       *(u16 *)0x060A4CF4 = 6;               sets the T bit from the signed
 *                                             comparison; `mov #6,r1` and
 *                                             `mov.w r1,@r3`)
 *   } else {
 *       *(u16 *)0x060A4D2A += 16;
 *       *(u16 *)0x060A4D2E -= 16;
 *       *(u16 *)0x060A4D34 += 16;
 *       *(u16 *)0x060A4D38 += 16;
 *       *(u16 *)0x060A4D3A -= 16;
 *       *(u16 *)0x060A4D3E += 16;
 *       *(u16 *)0x060A4D42 -= 16;
 *   }
 *
 * The comparison value is read once into r3 and the constant 16 stays in r2
 * for all seven updates; r1/r3 alternate as the scratch register. Nothing is
 * returned. */
#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4)
#define G_060A4D2A (*(volatile u16 *)0x060A4D2A)
#define G_060A4D2E (*(volatile u16 *)0x060A4D2E)
#define G_060A4D34 (*(volatile u16 *)0x060A4D34)
#define G_060A4D38 (*(volatile u16 *)0x060A4D38)
#define G_060A4D3A (*(volatile u16 *)0x060A4D3A)
#define G_060A4D3E (*(volatile u16 *)0x060A4D3E)
#define G_060A4D42 (*(volatile u16 *)0x060A4D42)

void FUN_0603be50(void)
{
    if ((s16)G_060A4D2A >= 16) {
        G_060A4CF4 = 6;
    } else {
        G_060A4D2A = (u16)(G_060A4D2A + 16);
        G_060A4D2E = (u16)(G_060A4D2E - 16);
        G_060A4D34 = (u16)(G_060A4D34 + 16);
        G_060A4D38 = (u16)(G_060A4D38 + 16);
        G_060A4D3A = (u16)(G_060A4D3A - 16);
        G_060A4D3E = (u16)(G_060A4D3E + 16);
        G_060A4D42 = (u16)(G_060A4D42 - 16);
    }
}
