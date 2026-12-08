/* ROM 0x0601E01A */
// @func 0x0601E01A DECOMPILED
#include "sh2.h"

/* Returns the AND of the two flag bytes at 0x060A4842 and 0x060A4843 and
 * clears both when that AND is non-zero (`tst` / `bt` skips the two stores,
 * which run in the order +3 then +2). The AND result is moved to r0 in the
 * `rts` delay slot, so the return value is the pre-clear AND, not 1. */
#define G_060A4842 (*(volatile u8 *)0x060A4842)
#define G_060A4843 (*(volatile u8 *)0x060A4843)

u32 FUN_0601e01a(void)
{
    u32 a = G_060A4842;
    u32 b = G_060A4843;
    u32 both = a & b;

    if (both != 0) {
        G_060A4843 = 0;
        G_060A4842 = 0;
    }
    return both;
}
