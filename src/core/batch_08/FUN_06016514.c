/* ROM 0x06016514 */
// @func 0x06016514 DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u32, u32);

/* Constructor for one effect/entity record: set up the sub-object at +0x14
 * with the parameter block at 0x0605A484, then tag the record as state 2.
 * The +0x14 bias is applied in the `jsr` delay slot, so the callee sees p+20. */
void FUN_06016514(u32 p)
{
    FUN_0600b006(p + 20, 0x0605A484);
    *(volatile u8 *)(p + 12) = 2;
    *(volatile u8 *)(p + 14) = 0;
}
