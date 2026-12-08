/* ROM 0x0600E670 */
// @func 0x0600E670 DECOMPILED
#include "sh2.h"

extern void FUN_0600e698(void);

/* Steps a three-word accumulator chain in 0x0609AB80 by the constant 0x100
 * and stores the new head back in 0x060A1432:
 *   tbl[0] = acc ; tbl[1] = tbl[0] + 0x100 ; tbl[2] = tbl[1] + 0x100
 *   acc    = tbl[2] + 0x100
 * then tail-calls FUN_0600e698 (bra, with the acc store in the delay slot).
 * The word at 0x0609AB80 is re-read from memory each time, hence volatile. */
void FUN_0600e670(void)
{
    volatile u16 *tbl = (volatile u16 *)0x0609AB80;
    u16 step = 0x100;

    tbl[0] = *(volatile u16 *)0x060A1432;
    tbl[1] = tbl[0] + step;
    tbl[2] = tbl[1] + step;
    *(volatile u16 *)0x060A1432 = tbl[2] + step;

    FUN_0600e698();
}
