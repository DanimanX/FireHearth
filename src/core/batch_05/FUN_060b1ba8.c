/* ROM 0x060B1BA8 */
// @func 0x060B1BA8 DECOMPILED
#include "sh2.h"

/* Writes three 32-bit words into the SH-2 on-chip register window
 * (0xFFFFFE00-0xFFFFFFFF) and returns the last one.  The peripheral is not
 * identified, so the locations stay named by address:
 *   +0x00 = arg1
 *   +0x10 = (s16)(arg0 >> 16)   -- sign-extended high half
 *   +0x14 = arg0 << 16
 * and the return value is the reloaded +0x14 word, which the volatile access
 * keeps from being folded away. */
#define G_FFFFFF00 (*(volatile u32 *)0xFFFFFF00)
#define G_FFFFFF10 (*(volatile u32 *)0xFFFFFF10)
#define G_FFFFFF14 (*(volatile u32 *)0xFFFFFF14)

u32 FUN_060b1ba8(u32 value, u32 extra)
{
    G_FFFFFF00 = extra;
    G_FFFFFF10 = (u32)(s32)(s16)(value >> 16);
    G_FFFFFF14 = value << 16;
    return G_FFFFFF14;
}
