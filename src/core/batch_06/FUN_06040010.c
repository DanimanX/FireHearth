/* ROM 0x06040010 */
// @func 0x06040010 DECOMPILED
#include "sh2.h"

/* Four 16-bit limit fields (+0x18, +0x1A, +0x1E, +0x20) are set to 16 and
 * the byte at +1 takes the current flag byte at 0x060BFC49. The byte store
 * sits in the rts delay slot; r0 also carries that flag on return, but the
 * value is only used as the store source here, so the routine is void. */
#define G_060BFC49 (*(volatile u8 *)0x060BFC49)

void FUN_06040010(u8 *a0)
{
    *(volatile u16 *)(a0 + 0x18) = 16;
    *(volatile u16 *)(a0 + 0x1A) = 16;
    *(volatile u16 *)(a0 + 0x1E) = 16;
    *(volatile u16 *)(a0 + 0x20) = 16;
    a0[1] = G_060BFC49;
}
