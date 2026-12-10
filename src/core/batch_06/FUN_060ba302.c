/* ROM 0x060BA302 */
// @func 0x060BA302 DECOMPILED
#include "sh2.h"

/* 24-byte records (shll2/shll2/shll/shll2/add => *24); byte at record +
 * arg2 + 11. */
u32 FUN_060ba302(u32 a0, u8 *a1)
{
    return a1[(a0 << 3) + (a0 << 4) + 11];
}
