/* ROM 0x0601665C */
// @func 0x0601665C DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u32, u32);

/* Same shape as FUN_06016514 but with the parameter block at 0x0605A594 and
 * state tag 7. */
void FUN_0601665c(u32 p)
{
    FUN_0600b006(p + 20, 0x0605A594);
    *(volatile u8 *)(p + 12) = 7;
    *(volatile u8 *)(p + 14) = 0;
}
