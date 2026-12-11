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
    if (FUN_060ad176() == 2UL) {
        const u32 *s = (const u32 *)src;
        volatile u32 *dst = (volatile u32 *)0x25F00000UL + (FUN_060b5e9c(bank) << 8) + offset;
        if (count == 1UL) {
            *dst = *s;
        } else {
            FUN_060ac84c((void *)dst, s, count << 2);
        }
    } else {
        const u16 *s = (const u16 *)src;
        volatile u16 *dst = (volatile u16 *)0x25F00000UL + (FUN_060b5e9c(bank) << 8) + offset;
        if (count == 1UL) {
            *dst = *s;
        } else {
            FUN_060ac84c((void *)dst, s, count << 1);
        }
    }
}
