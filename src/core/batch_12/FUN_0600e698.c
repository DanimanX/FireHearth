/* ROM 0x0600E698 */
// @func 0x0600E698 DECOMPILED
#include "sh2.h"

extern void FUN_0600e700(s32 idx);

/* Temporarily re-points the accumulator 0x060A1432 at the table entry
 * selected by the byte at 0x060BFC30, calls FUN_0600e700 with that index and
 * restores the accumulator:
 *   u16 saved = *acc ; *acc = tbl[*(s8 *)0x060BFC30] ;
 *   FUN_0600e700(*(s8 *)0x060BFC30) ; *acc = saved
 * The index is fetched with `mov.b @r1,r2` and used directly (no extu), so
 * it is treated as a signed byte here. */
void FUN_0600e698(void)
{
    volatile u16 *acc = (volatile u16 *)0x060A1432;
    volatile u16 *tbl = (volatile u16 *)0x0609AB80;
    u16 saved = *acc;
    s8 idx = *(volatile s8 *)0x060BFC30;

    *acc = tbl[idx];
    FUN_0600e700(idx);
    *acc = saved;
}
