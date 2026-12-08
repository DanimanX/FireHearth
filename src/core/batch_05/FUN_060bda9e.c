/* ROM 0x060BDA9E */
// @func 0x060BDA9E DECOMPILED
#include "sh2.h"

/* Clears bit 0 of the same word FUN_060bda8c sets it on: 0xFFFFFF8C +
 * index * 16, inside the SH-2 on-chip register window; the register is not
 * identified.  The store is in the rts delay slot. */
#define G_FFFFFF8C 0xFFFFFF8Cu

void FUN_060bda9e(u32 index)
{
    volatile u32 *p = (volatile u32 *)(G_FFFFFF8C + index * 16u);

    *p &= ~1u;
}
