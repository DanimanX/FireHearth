/* ROM 0x0601D252 */
// @func 0x0601D252 DECOMPILED
#include "sh2.h"

/* AND of three byte flags of the block at 0x060BFC4A (offsets 9, 0x13,
 * 0x1D = absolute 0x060BFC53, 0x060BFC5D, 0x060BFC67). `mov.b` zero-extends,
 * so the result is a plain 0..255 byte, not a sign-extended char. */
#define G_060BFC4A_AT(i) (*(volatile u8 *)(0x060BFC4Au + (u32)(i)))

u32 FUN_0601d252(void)
{
    return (u32)(G_060BFC4A_AT(9) & G_060BFC4A_AT(0x13) & G_060BFC4A_AT(0x1D));
}
