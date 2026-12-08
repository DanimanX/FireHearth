/* ROM 0x0601DB64 */
// @func 0x0601db64 DECOMPILED
#include "sh2.h"

/* Bitmap in work RAM: 0x060BFC6A + (a0 >> 3), one bit per a0. */
#define G_060BFC6A ((volatile u8 *)0x060BFC6A)

/* Sets bit (a0 & 7) of byte (a0 >> 3). Note the original calls the ROM's
 * bit-mask helper FUN_06055db0, which takes its shift count in r1 and its
 * base value in r0 -- a hand-written routine with a non-C convention -- so
 * the operation is expressed here as the equivalent shift. */
void FUN_0601db64(u16 a0)
{
    volatile u8 *p = G_060BFC6A + (u32)(a0 >> 3);

    *p |= (u8)(1u << (a0 & 7));
}
