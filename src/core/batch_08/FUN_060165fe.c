/* ROM 0x060165FE */
// @func 0x060165FE DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u32, u32);

/* Same shape as FUN_06016514 but with the parameter block at 0x0605A4C4 and
 * state tag 6. */
void FUN_060165fe(u32 p)
{
    FUN_0600b006(p + 20, 0x0605A4C4);
    *(volatile u8 *)(p + 12) = 6;
    *(volatile u8 *)(p + 14) = 0;
}
