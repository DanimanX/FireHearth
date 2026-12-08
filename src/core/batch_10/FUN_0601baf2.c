/* ROM 0x0601BAF2 */
// @func 0x0601BAF2 DECOMPILED
#include "sh2.h"

extern void FUN_0601ba90(u32, u32, u32);

/* Same shape as FUN_0600bf82 (the two bodies differ only in the callee):
 * calls FUN_0601ba90 with the +8 word of arg 3 zeroed, then restores it. */
void FUN_0601baf2(u32 a, u32 b, u32 p)
{
    u32 saved = *(volatile u32 *)(p + 8);

    *(volatile u32 *)(p + 8) = 0;
    FUN_0601ba90(a, b, p);
    *(volatile u32 *)(p + 8) = saved;
}
