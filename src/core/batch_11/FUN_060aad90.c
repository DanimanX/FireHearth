/* ROM 0x060AAD90 */
// @func 0x060aad90 DECOMPILED
#include "sh2.h"

/* Zeroes a 15-byte record: two longs at +0/+4 and seven bytes at +8..+0xE.
 * The original clears through a u8 zero value (every store is preceded by
 * `extu.b`), which is reproduced here. */
void FUN_060aad90(u8 *p)
{
    u8 z = 0;

    *(volatile u32 *)(p + 0) = z;
    *(volatile u32 *)(p + 4) = z;
    p[8] = z;
    p[9] = z;
    p[10] = z;
    p[11] = z;
    p[12] = z;
    p[13] = z;
    p[14] = z;
}
