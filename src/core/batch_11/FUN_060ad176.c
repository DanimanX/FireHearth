/* ROM 0x060AD176 */
// @func 0x060ad176 DECOMPILED
#include "sh2.h"

/* Halfword status register in work RAM; only bits 12-13 are read here. */
#define G_060C263A (*(volatile u16 *)0x060C263A)

/* Returns the two-bit field at bits 12..13. The original masks with the
 * literal 0x3000 and then performs twelve arithmetic shifts right. */
s32 FUN_060ad176(void)
{
    return (s32)(((u32)G_060C263A & 0x3000u) >> 12);
}
