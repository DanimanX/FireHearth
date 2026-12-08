/* ROM 0x060500EA */
// @func 0x060500EA DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u32, u32);

#define TBL_060824A8 0x060824A8u

/* Initialises one 0x2C-byte object: state byte at +0xC = 6, then hands the
 * sub-object at +0x14 the table pointer 0x060824A8, then clears the two
 * words at +0x28 and +0x2C (one shared zero register in ROM). */
void FUN_060500ea(u32 p)
{
    *(volatile u8 *)(p + 12) = 6;
    FUN_0600b006(p + 20, TBL_060824A8);
    *(volatile u32 *)(p + 40) = 0;
    *(volatile u32 *)(p + 44) = 0;
}
