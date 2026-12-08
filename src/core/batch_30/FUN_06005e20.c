/* ROM 0x06005E20 */
// @func 0x06005E20 DECOMPILED
#include "sh2.h"

/* One-shot initialiser with two early-outs.
 *   pool 0x06005EEC = 0x060BFBB4 -> read as u32 (`mov.l @r3,r0`),
 *       0x060BFBB4 != 0 then return          (`tst r0,r0` / `bf`).
 *   pool 0x06005EF0 = 0x060A141A -> read as u16, `extu.w` + `cmp/eq #2`,
 *       equal to 2 then return.
 *   Otherwise nine word stores into HIGH_WORK_RAM.  The first four are
 *   immediates (`mov #64` / `mov #16` / `mov #32`); the last five are
 *   PC-relative word literals: 0x06005ECC = 0x0400, 0x06005ECE = 0x0200,
 *   0x06005ED0 = 0x0100, 0x06005ED2 = 0x1000, 0x06005ED4 = 0x0800.
 * No arguments and no return value (`rts` with a `nop` delay slot). */
#define G_060BFBB4 (*(u32 *)0x060BFBB4)
#define G_060A141A (*(u16 *)0x060A141A)

void FUN_06005e20(void)
{
    if (G_060BFBB4 != 0)
        return;
    if (G_060A141A == 2)
        return;

    *(u16 *)0x060BFBBC = 64;
    *(u16 *)0x060BFBC0 = 16;
    *(u16 *)0x060BFBBE = 32;
    *(u16 *)0x060BFBC2 = 0x0400;
    *(u16 *)0x060BFBC4 = 0x0200;
    *(u16 *)0x060BFBC6 = 0x0100;
    *(u16 *)0x060BFBC8 = 0x1000;
    *(u16 *)0x060BFBCA = 0x0800;
}
