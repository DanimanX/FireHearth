/* ROM 0x060AA6E8 */
// @func 0x060AA6E8 DECOMPILED
#include "sh2.h"

/* Raises the flag byte at 0x060C0D00 to 1 when the 32-bit value at
 * 0x060C0CA4 is >= the halfword at 0x060C0C9A (zero-extended by `extu.w`).
 * The compare is signed (`cmp/ge`); the flag is only written when the test
 * passes. The meaning of both globals is unknown, so they keep G_ names. */
#define G_060C0C9A (*(volatile u16 *)0x060C0C9A)
#define G_060C0CA4 (*(volatile u32 *)0x060C0CA4)
#define G_060C0D00 (*(volatile u8 *)0x060C0D00)

void FUN_060aa6e8(void)
{
    s32 count = (s32)(u32)G_060C0C9A;
    s32 limit = (s32)G_060C0CA4;

    if (limit >= count)
        G_060C0D00 = 1;
}
