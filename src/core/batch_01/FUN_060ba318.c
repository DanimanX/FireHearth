/* ROM 0x060BA318 */
// @func 0x060BA318 DECOMPILED
#include "sh2.h"

/* Unconditional tail call: put 0x00FFFFFF in r4 and `bra` to FUN_060ba324,
 * which takes one argument (see work/decomp/060ba324_FUN_060ba324.c). No
 * registers are saved and nothing follows the branch, so this is a plain
 * forwarder and the callee's r0 flows back to our caller. */
extern void FUN_060ba324(u32 arg);

void FUN_060ba318(void)
{
    FUN_060ba324(0x00FFFFFFu);
}
