/* ROM 0x060BD998 */
// @func 0x060BD998 DECOMPILED
#include "sh2.h"

/* Configures SH-2 on-chip DMAC channel ch (0 or 1) from parameter block prm
 * according to the bitmask in prm[9] (Sega SBL DMA_CpuSetPrm). Updates SAR,
 * DAR, TCR, CHCR (at 0xFFFFFF80 + ch*16), and DRCR (at 0xFFFFFE71 + ch). */
void FUN_060bd998(u32 *prm, u32 ch)
{
    volatile u32 *chcr_ptr;
    u32 chcr;

    if ((prm[9] & 0x0001U) == 0x0001U) {
        *(volatile u32 *)(0xFFFFFF80U + (ch << 4)) = prm[0];
    }

    if ((prm[9] & 0x0002U) == 0x0002U) {
        *(volatile u32 *)(0xFFFFFF84U + (ch << 4)) = prm[1];
    }

    if ((prm[9] & 0x0004U) == 0x0004U) {
        *(volatile u32 *)(0xFFFFFF88U + (ch << 4)) = prm[2];
    }

    chcr_ptr = (volatile u32 *)(0xFFFFFF8CU + (ch << 4));
    chcr = *chcr_ptr;

    if ((prm[9] & 0x0008U) == 0x0008U) {
        chcr = (chcr & 0xFFFF3FFFU) | (prm[3] << 14);
    }

    if ((prm[9] & 0x0010U) == 0x0010U) {
        chcr = (chcr & 0xFFFFCFFFU) | (prm[4] << 12);
    }

    if ((prm[9] & 0x0020U) == 0x0020U) {
        chcr = (chcr & 0xFFFFF3FFU) | prm[5];
    }

    if ((prm[9] & 0x0040U) == 0x0040U) {
        chcr = (chcr & 0xFFFFFDFFU) | prm[6];
    }

    chcr &= ~0x00000010U;
    chcr &= ~0x00000008U;

    if ((prm[9] & 0x0080U) == 0x0080U) {
        chcr = (chcr & ~0x00000004U) | prm[7];
    }

    if ((prm[9] & 0x0200U) == 0x0200U) {
        chcr &= ~0x00000002U;
    }

    *chcr_ptr = chcr;

    if ((prm[9] & 0x0100U) == 0x0100U) {
        *(volatile u8 *)(0xFFFFFE71U + ch) = (u8)prm[8];
    }
}
