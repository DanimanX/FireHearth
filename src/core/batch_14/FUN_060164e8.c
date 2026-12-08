/* ROM 0x060164E8 */
// @func 0x060164E8 DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u8 *, u32);
extern void FUN_0600b432(u32 *);

/* Initialises the sub-object at +0x14 from the descriptor at 0x0605A474 and
 * clears the two 12-byte blocks at +0x28 and +0x34, then sets mode 1 and
 * sub-state 0.  0x0605A474 is a constant address (pool word), passed in r5. */
void FUN_060164e8(u8 *obj)
{
    FUN_0600b006(obj + 0x14, 0x0605A474);
    FUN_0600b432((u32 *)(obj + 0x28));
    FUN_0600b432((u32 *)(obj + 0x34));
    *(volatile u8 *)(obj + 0x0c) = 1;
    *(volatile u8 *)(obj + 0x0e) = 0;
}
