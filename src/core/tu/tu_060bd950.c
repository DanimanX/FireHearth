/* Translation unit tu_060bd950 (0x060BD950..0x060BDA8C) */
#include "sh2.h"

#define G_FFFFFFB0 (*(volatile u32 *)0xFFFFFFB0)

/* @func 0x060BD950 DECOMPILED */
void FUN_060bd950(volatile u32 *p)
{
    u32 v = G_FFFFFFB0;

    if ((p[2] & 1) == 1) {
        v &= 0xFFFFFFF7u;
        v |= p[0];
    }
    if ((p[2] & 8) == 8) {
        v &= 0xFFFFFFFEu;
        v |= p[1];
    }
    if ((p[2] & 2) == 2)
        v &= 0xFFFFFFFBu;
    if ((p[2] & 4) == 4)
        v &= 0xFFFFFFFDu;
    G_FFFFFFB0 = v;
}

/* @func 0x060BD998 DECOMPILED */
void FUN_060bd998(volatile u32 *prm, u32 ch)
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
