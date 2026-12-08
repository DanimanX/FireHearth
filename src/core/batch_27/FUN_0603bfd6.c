/* ROM 0x0603BFD6 */
// @func 0x0603bfd6 DECOMPILED
#include "sh2.h"

/* Two branches selected by the signed halfword at 0x060A4D36 against -304
 * (the PC-relative literal at 0x0603C044 is 0xFED0, sign-extended by
 * `mov.w @(disp,pc),r2` and read with `cmp/gt r2,r3`, i.e. T = r3 > -304):
 *
 *   r3 > -304 : subtract 16 from each of the six halfwords 0x060A4D2C,
 *               0x060A4D30, 0x060A4D32, 0x060A4D36, 0x060A4D3A and
 *               0x060A4D3E (each `mov.w @rN,rX` / `add #-16` / `mov.w rX,@rN`).
 *   otherwise : FUN_0603b098(), then add 672 (0x02A0, literal at 0x0603C042)
 *               to 0x060A4D32, 0x060A4D36 and 0x060A4D3A, and store the
 *               halfword 12 to 0x060A4CF4 (`mov #12,r2` in the `bra` delay
 *               slot at 0x0603C00A).
 * Nothing is returned. */
#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4)
#define G_060A4D2C (*(volatile u16 *)0x060A4D2C)
#define G_060A4D30 (*(volatile u16 *)0x060A4D30)
#define G_060A4D32 (*(volatile u16 *)0x060A4D32)
#define G_060A4D36 (*(volatile u16 *)0x060A4D36)
#define G_060A4D3A (*(volatile u16 *)0x060A4D3A)
#define G_060A4D3E (*(volatile u16 *)0x060A4D3E)

extern void FUN_0603b098(void);

void FUN_0603bfd6(void)
{
    if ((s16)G_060A4D36 > (s16)-304) {          /* 0xFED0 */
        G_060A4D2C -= 16;
        G_060A4D30 -= 16;
        G_060A4D32 -= 16;
        G_060A4D36 -= 16;
        G_060A4D3A -= 16;
        G_060A4D3E -= 16;
    } else {
        FUN_0603b098();
        G_060A4D32 += 0x02A0;
        G_060A4D36 += 0x02A0;
        G_060A4D3A += 0x02A0;
        G_060A4CF4 = 12;
    }
}
