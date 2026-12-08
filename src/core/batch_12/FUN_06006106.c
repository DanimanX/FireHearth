/* ROM 0x06006106 */
// @func 0x06006106 DECOMPILED
#include "sh2.h"

/* Same shape as FUN_060060e0 for the second dispatch group: a NULL first
 * argument restores the built-in routines 0x06006154 / 0x0600615C /
 * 0x060061BA.
 * Note the tst r4,r4 is issued *before* the pool load of r7; the group's
 * second slot (0x06083F34) is filled from r5 in both paths. */
void FUN_06006106(u32 handler, u32 a1, u32 a2)
{
    if (handler == 0) {
        *(volatile u32 *)0x06083F2C = 0x06006154;
        *(volatile u32 *)0x06083F34 = 0x0600615C;
        *(volatile u32 *)0x06083F38 = 0x060061BA;
    } else {
        *(volatile u32 *)0x06083F2C = handler;
        *(volatile u32 *)0x06083F34 = a1;
        *(volatile u32 *)0x06083F38 = a2;
    }
}
