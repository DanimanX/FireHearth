/* ROM 0x06016770 */
// @func 0x06016770 DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u32, u32);

/* Same shape as FUN_06016514 but with the parameter block at 0x0605A574 and
 * state tag 10. */
void FUN_06016770(u32 p)
{
    FUN_0600b006(p + 20, 0x0605A574);
    *(volatile u8 *)(p + 12) = 10;
    *(volatile u8 *)(p + 14) = 0;
}
