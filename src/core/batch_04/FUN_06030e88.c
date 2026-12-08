/* ROM 0x06030E88 */
// @func 0x06030E88 DECOMPILED
#include "sh2.h"

extern void FUN_06030f88(void);

/* Same shape as FUN_06030e6e but with a *differential* snapshot: FUN_06030f88
 * adds the current values of 0x060A48E4 / 0x060A48E0 / 0x060A48E8 (High Work
 * RAM) into the shadow at 0x060A49A0..0x060A49AA instead of overwriting it. The
 * state word at 0x060A49AC is then set to 3 (`mov #3,r2`, store in the `rts`
 * delay slot). Meaning of the state word unknown. */
#define G_060A49AC (*(volatile u16 *)0x060A49AC)

void FUN_06030e88(void)
{
    FUN_06030f88();
    G_060A49AC = 3;
}
