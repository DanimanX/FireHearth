/* ROM 0x060ACB08 */
// @func 0x060ACB08 DECOMPILED
#include "sh2.h"

extern u32 FUN_060ad176(void);
extern u32 FUN_060b5e9c(u32 arg0);
extern void FUN_060ac84c(void *dst, const void *src, u32 size);

/* Writes one or more palette entries into uncached VDP2 Color RAM (0x25F00000),
 * selecting 32-bit stride in color RAM mode 2 or 16-bit stride otherwise. */
void FUN_060acb08(u32 bank, u32 offset, u32 count, const void *src)
{
    u32 base;
    u32 dst;

    if (FUN_060ad176() == 2UL) {
        base = FUN_060b5e9c(bank);
        dst = 0x25F00000UL + (base << 10) + (offset << 2);
        if (count == 1UL) {
            *(volatile u32 *)dst = *(const u32 *)src;
            return;
        }
        FUN_060ac84c((void *)dst, src, count << 2);
    } else {
        base = FUN_060b5e9c(bank);
        dst = 0x25F00000UL + (base << 9) + (offset << 1);
        if (count == 1UL) {
            *(volatile u16 *)dst = *(const u16 *)src;
            return;
        }
        FUN_060ac84c((void *)dst, src, count << 1);
    }
}
