/* ROM 0x0600B07C */
// @func 0x0600B07C DECOMPILED
#include "sh2.h"

/* Field initialiser: three 32-bit values are each mirrored into two struct
 * slots (0x64/0x50, 0x68/0x54) and two 16-bit values go to 0x48/0x4A.
 * The 5th value is read from the caller's stack (`mov.l @r15,r3` with sp
 * untouched) and the 0x54 store sits in the `rts` delay slot. */
void FUN_0600b07c(u32 p, u16 a1, u16 a2, u32 a3, u32 a4)
{
    *(volatile u16 *)(p + 0x48) = a1;
    *(volatile u16 *)(p + 0x4A) = a2;
    *(volatile u32 *)(p + 0x64) = a3;
    *(volatile u32 *)(p + 0x50) = a3;
    *(volatile u32 *)(p + 0x68) = a4;
    *(volatile u32 *)(p + 0x54) = a4;
}
