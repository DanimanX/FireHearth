/* ROM 0x060BA2EE */
// @func 0x060BA2EE DECOMPILED
#include "sh2.h"

/* 12-byte records; byte at record + arg2 + 11. The base is fully computed
 * (shll2/shll2/shll/add), so no external table pointer is involved. */
u32 FUN_060ba2ee(u32 a0, u32 a1)
{
    return *(volatile u8 *)(a0 * 12 + a1 + 11);
}
