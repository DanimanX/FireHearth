/* ROM 0x0600E3F6 */
// @func 0x0600E3F6 DECOMPILED
#include "sh2.h"

extern void FUN_0600e4c0(s32);

#define G_060A1432 (*(volatile u16 *)0x060A1432)   /* captured timer value */
#define G_060A4836 (*(volatile u16 *)0x060A4836)   /* latch of the above    */
#define G_060A4838 (*(volatile u16 *)0x060A4838)   /* elapsed delta         */

/* Latches the free-running counter 0x060A1432 into 0x060A4836, runs
 * FUN_0600e4c0(1), then stores the elapsed delta. Note the value is reloaded
 * rather than kept in a register: 0x060A1432 is volatile. The halfword store
 * of the delta sits in the `rts` delay slot. */
void FUN_0600e3f6(void)
{
    G_060A4836 = G_060A1432;
    FUN_0600e4c0(1);
    G_060A4838 = G_060A1432 - G_060A4836;
}
