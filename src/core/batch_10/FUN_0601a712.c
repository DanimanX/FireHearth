/* ROM 0x0601A712 */
// @func 0x0601A712 DECOMPILED
#include "sh2.h"

extern void FUN_0601a750(void);
extern s32 FUN_0601aad2(void);

#define G_060A48C2 (*(volatile s8 *)0x060A48C2)   /* screen/state selector */

/* Mode dispatch on the selector byte. Mode 1 runs FUN_0601a750 and then
 * falls through to the common return; mode 2 tail-jumps to FUN_0601aad2
 * (`bra FUN_0601aad2` with `lds.l @r15+,pr` in the delay slot), so this
 * function's result is whatever that routine leaves in r0. */
s32 FUN_0601a712(void)
{
    if (G_060A48C2 == 1)
        FUN_0601a750();
    if (G_060A48C2 == 2)
        return FUN_0601aad2();
    return G_060A48C2;
}
