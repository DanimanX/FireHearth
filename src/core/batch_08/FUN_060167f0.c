/* ROM 0x060167F0 */
// @func 0x060167F0 DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u32, u32);

/* Same shape as FUN_06016514 but with the parameter block at 0x0605A5E4 and
 * state tag 17. */
void FUN_060167f0(u32 p)
{
    FUN_0600b006(p + 20, 0x0605A5E4);
    *(volatile u8 *)(p + 12) = 17;
    *(volatile u8 *)(p + 14) = 0;
}
