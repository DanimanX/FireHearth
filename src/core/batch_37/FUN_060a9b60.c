/* ROM 0x060A9B60 */
// @func 0x060A9B60 DECOMPILED
#include "sh2.h"
extern int  _builtin_get_imask(void);
extern void _builtin_set_imask(int mask);
extern void FUN_06055f78(u32 dst, u32 src, u32 size);
extern void FUN_060b5bc4(u32 *prm, u32 ch);
extern void FUN_060b5c24(u32 ch);

/* Copies `size` bytes from `src` to `dst` with interrupts masked to level 15.
 * Falls back to CPU copy (FUN_06055f78) when either address lies in Low Work
 * RAM (0x00200000..0x002FFFFF or 0x20200000..0x202FFFFF); otherwise configures
 * and starts an SCU DMA channel 0 transfer via FUN_060b5bc4 / FUN_060b5c24. */
void FUN_060a9b60(u32 dst, u32 src, u32 size)
{
    int saved_imask;
    u32 dma_prm[10];

    saved_imask = _builtin_get_imask();
    _builtin_set_imask(15);

    if ((dst >= 0x20200000UL && dst < 0x20300000UL) ||
        (dst >= 0x00200000UL && dst < 0x00300000UL) ||
        (src >= 0x20200000UL && src < 0x20300000UL) ||
        (src >= 0x00200000UL && src < 0x00300000UL)) {
        *(volatile u8 *)0x060C0C78 = 0;
        FUN_06055f78(dst, src, size);
    } else {
        *(volatile u8 *)0x060C0C78 = 1;
        *(volatile u32 *)0x060C0C70 = dst;
        *(volatile u32 *)0x060C0C74 = size;

        dma_prm[0] = src;
        dma_prm[1] = dst;
        dma_prm[2] = size;
        dma_prm[3] = 256UL;

        if (((dst >= 0x25A00000UL) & (dst < 0x25FE0000UL)) ||
            ((dst >= 0x05A00000UL) & (dst < 0x05FE0000UL))) {
            dma_prm[4] = 1UL;
        } else {
            dma_prm[4] = 2UL;
        }

        dma_prm[5] = 0UL;
        dma_prm[6] = 0UL;
        dma_prm[7] = 0UL;
        dma_prm[8] = 7UL;
        dma_prm[9] = 3UL;

        FUN_060b5bc4(dma_prm, 0UL);
        FUN_060b5c24(0UL);
    }

    *(volatile u8 *)0x060C0C79 = 1;

    _builtin_set_imask(saved_imask);
}
