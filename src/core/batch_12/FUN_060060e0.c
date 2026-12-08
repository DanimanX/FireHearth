/* ROM 0x060060E0 */
// @func 0x060060E0 DECOMPILED
#include "sh2.h"

/* Installs the three handlers of one dispatch group.  A NULL first argument
 * resets the group to the built-in routines 0x0600614C / 0x0600615C /
 * 0x060061BA instead of storing the caller's values.
 * The three globals are pointer-sized slots in work RAM; their meaning is
 * otherwise unknown. */
void FUN_060060e0(u32 handler, u32 a1, u32 a2)
{
    if (handler == 0) {
        *(volatile u32 *)0x06083F28 = 0x0600614C;
        *(volatile u32 *)0x06083F30 = 0x0600615C;
        *(volatile u32 *)0x06083F38 = 0x060061BA;
    } else {
        *(volatile u32 *)0x06083F28 = handler;
        *(volatile u32 *)0x06083F30 = a1;
        *(volatile u32 *)0x06083F38 = a2;
    }
}
