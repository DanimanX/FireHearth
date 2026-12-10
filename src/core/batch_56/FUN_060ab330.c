/* ROM 0x060AB330 */
// @func 0x060AB330 DECOMPILED
#include "sh2.h"

/* Configures a VDP2 scroll screen (RBG0, RBG1, NBG0..NBG3) from a scroll
 * configuration descriptor into the VDP2 shadow registers, then computes map
 * offset and plane address entries from the VRAM plane addresses.
 *
 * Screen IDs (sclnum):
 *   1  = RBG0, 2  = RBG1, 4  = NBG0, 8  = NBG1, 16 = NBG2, 32 = NBG3 */

#define G_BGON        (*(volatile u16 *)0x060C264C)
#define G_N_REG       ((volatile u16  *)0x060C2654)
#define G_SCL_RA      (*(volatile u8  *)0x060C34FC)
#define G_SCL_RB      (*(volatile u8  *)0x060C34FD)
#define G_SCL_PROCESS (*(volatile u16 *)0x060C54D8)

#define VDP2_VRAM_BASE 0x25E00000UL

/* Offsets in u16 units from G_N_REG (0x060C2654) */
#define N_CHCTLA 0   /* +0x00 */
#define N_CHCTLB 1   /* +0x02 */
#define N_PNCN0  4   /* +0x08 */
#define N_PNCN1  5   /* +0x0A */
#define N_PNCN2  6   /* +0x0C */
#define N_PNCN3  7   /* +0x0E */
#define N_PNCR   8   /* +0x10 */
#define N_PLSZ   9   /* +0x12 */
#define N_MPOFN  10  /* +0x14 */
#define N_MPOFR  11  /* +0x16 */
#define N_MPABN0 12  /* +0x18 */
#define N_MPABN1 14  /* +0x1C */
#define N_MPABN2 16  /* +0x20 */
#define N_MPABN3 18  /* +0x24 */
#define N_MPABRA 20  /* +0x28 */
#define N_MPABRB 28  /* +0x38 */

void FUN_060ab330(u16 sclnum, u8 *scfg)
{
    volatile u16 *mpoff_ptr;
    volatile u16 *mp1;
    volatile u16 *mp2;
    u32 *plate_addr;
    u16  flip_bit;
    u16  mpoff_shift;
    u16  map_pairs;
    u16  unit;
    u16  map_off;
    u16  tmp;
    u16  i;

    mp2 = (volatile u16 *)0;
    mpoff_ptr = &G_N_REG[N_MPOFN];
    mp1 = &G_N_REG[N_MPABN0];
    mpoff_shift = 0;
    map_pairs = 0;

    flip_bit = (u16)(((u16)scfg[8] << 14) & 0x4000);

    switch (sclnum) {
    case 4: /* NBG0 */
        G_BGON = (u16)((G_BGON & 0xFFFE) | (u16)(scfg[0] & 1));
        G_N_REG[N_CHCTLA] = (u16)((G_N_REG[N_CHCTLA] & 0xFFFE) | (u16)(scfg[1] & 1));
        G_N_REG[N_PNCN0] = *(u16 *)(scfg + 10);
        G_N_REG[N_PNCN0] = (u16)((G_N_REG[N_PNCN0] & 0x7FFF) | (((u16)scfg[2] << 15) & 0x8000));
        G_N_REG[N_PNCN0] = (u16)((G_N_REG[N_PNCN0] & 0xBFFF) | flip_bit);
        G_N_REG[N_PLSZ] = (u16)((G_N_REG[N_PLSZ] & 0xFFFC) | (u16)(scfg[3] & 3));
        G_N_REG[N_CHCTLA] = (u16)((G_N_REG[N_CHCTLA] & 0xFFF3) | (((u16)scfg[4] << 2) & 0x000C));
        G_N_REG[N_CHCTLA] = (u16)((G_N_REG[N_CHCTLA] & 0xFF8F) | (((u16)scfg[5] << 4) & 0x0070));
        G_N_REG[N_CHCTLA] = (u16)((G_N_REG[N_CHCTLA] & 0xFFFD) | (((u16)scfg[6] << 1) & 0x0002));
        G_N_REG[N_MPOFN] &= 0xFFF0;
        mpoff_ptr = &G_N_REG[N_MPOFN];
        mpoff_shift = 0;
        mp1 = &G_N_REG[N_MPABN0];
        map_pairs = 2;
        break;

    case 8: /* NBG1 */
        G_BGON = (u16)((G_BGON & 0xFFFD) | (((u16)scfg[0] << 1) & 0x0002));
        G_N_REG[N_CHCTLA] = (u16)((G_N_REG[N_CHCTLA] & 0xFEFF) | (((u16)scfg[1] << 8) & 0x0100));
        G_N_REG[N_PNCN1] = *(u16 *)(scfg + 10);
        G_N_REG[N_PNCN1] = (u16)((G_N_REG[N_PNCN1] & 0x7FFF) | (((u16)scfg[2] << 15) & 0x8000));
        G_N_REG[N_PNCN1] = (u16)((G_N_REG[N_PNCN1] & 0xBFFF) | flip_bit);
        G_N_REG[N_PLSZ] = (u16)((G_N_REG[N_PLSZ] & 0xFFF3) | (((u16)scfg[3] << 2) & 0x000C));
        G_N_REG[N_CHCTLA] = (u16)((G_N_REG[N_CHCTLA] & 0xF3FF) | (((u16)scfg[4] << 10) & 0x0C00));
        G_N_REG[N_CHCTLA] = (u16)((G_N_REG[N_CHCTLA] & 0xCFFF) | (((u16)scfg[5] << 12) & 0x3000));
        G_N_REG[N_CHCTLA] = (u16)((G_N_REG[N_CHCTLA] & 0xFDFF) | (((u16)scfg[6] << 9) & 0x0200));
        G_N_REG[N_MPOFN] &= 0xFF0F;
        mpoff_ptr = &G_N_REG[N_MPOFN];
        mpoff_shift = 4;
        mp1 = &G_N_REG[N_MPABN1];
        map_pairs = 2;
        break;

    case 16: /* NBG2 */
        G_BGON = (u16)((G_BGON & 0xFFFB) | (((u16)scfg[0] << 2) & 0x0004));
        G_N_REG[N_CHCTLB] = (u16)((G_N_REG[N_CHCTLB] & 0xFFFE) | (u16)(scfg[1] & 1));
        G_N_REG[N_PNCN2] = *(u16 *)(scfg + 10);
        G_N_REG[N_PNCN2] = (u16)((G_N_REG[N_PNCN2] & 0x7FFF) | (((u16)scfg[2] << 15) & 0x8000));
        G_N_REG[N_PNCN2] = (u16)((G_N_REG[N_PNCN2] & 0xBFFF) | flip_bit);
        G_N_REG[N_PLSZ] = (u16)((G_N_REG[N_PLSZ] & 0xFFCF) | (((u16)scfg[3] << 4) & 0x0030));
        G_N_REG[N_CHCTLB] = (u16)((G_N_REG[N_CHCTLB] & 0xFFFD) | (((u16)scfg[5] << 1) & 0x0002));
        G_N_REG[N_MPOFN] &= 0xF0FF;
        mpoff_ptr = &G_N_REG[N_MPOFN];
        mpoff_shift = 8;
        mp1 = &G_N_REG[N_MPABN2];
        map_pairs = 2;
        break;

    case 32: /* NBG3 */
        G_BGON = (u16)((G_BGON & 0xFFF7) | (((u16)scfg[0] << 3) & 0x0008));
        G_N_REG[N_CHCTLB] = (u16)((G_N_REG[N_CHCTLB] & 0xFFEF) | (((u16)scfg[1] << 4) & 0x0010));
        G_N_REG[N_PNCN3] = *(u16 *)(scfg + 10);
        G_N_REG[N_PNCN3] = (u16)((G_N_REG[N_PNCN3] & 0x7FFF) | (((u16)scfg[2] << 15) & 0x8000));
        G_N_REG[N_PNCN3] = (u16)((G_N_REG[N_PNCN3] & 0xBFFF) | flip_bit);
        G_N_REG[N_PLSZ] = (u16)((G_N_REG[N_PLSZ] & 0xFF3F) | (((u16)scfg[3] << 6) & 0x00C0));
        G_N_REG[N_CHCTLB] = (u16)((G_N_REG[N_CHCTLB] & 0xFFDF) | (((u16)scfg[5] << 5) & 0x0020));
        G_N_REG[N_MPOFN] &= 0x0FFF;
        mpoff_ptr = &G_N_REG[N_MPOFN];
        mpoff_shift = 12;
        mp1 = &G_N_REG[N_MPABN3];
        map_pairs = 2;
        break;

    case 1: /* RBG0 */
        G_BGON = (u16)((G_BGON & 0xFFEF) | (((u16)scfg[0] << 4) & 0x0010));
        G_N_REG[N_CHCTLB] = (u16)((G_N_REG[N_CHCTLB] & 0xFEFF) | (((u16)scfg[1] << 8) & 0x0100));
        G_N_REG[N_PNCR] = *(u16 *)(scfg + 10);
        G_N_REG[N_PNCR] = (u16)((G_N_REG[N_PNCR] & 0x7FFF) | (((u16)scfg[2] << 15) & 0x8000));
        G_N_REG[N_PNCR] = (u16)((G_N_REG[N_PNCR] & 0xBFFF) | flip_bit);
        G_N_REG[N_CHCTLB] = (u16)((G_N_REG[N_CHCTLB] & 0xFBFF) | (((u16)scfg[4] << 10) & 0x0400));
        G_N_REG[N_CHCTLB] = (u16)((G_N_REG[N_CHCTLB] & 0x8FFF) | (((u16)scfg[5] << 12) & 0x7000));
        G_N_REG[N_CHCTLB] = (u16)((G_N_REG[N_CHCTLB] & 0xFDFF) | (((u16)scfg[6] << 9) & 0x0200));
        map_pairs = 8;

        if (G_SCL_RA == 1 && G_SCL_RB == 1) {
            G_N_REG[N_MPOFR] &= 0xFFF0;
            mpoff_ptr = &G_N_REG[N_MPOFR];
            mpoff_shift = 0;
            mp1 = &G_N_REG[N_MPABRA];
            mp2 = &G_N_REG[N_MPABRB];

            tmp = (u16)((((u16)scfg[3] << 8) & 0x0300) | (((u16)scfg[3] << 12) & 0x3000));
            G_N_REG[N_PLSZ] = (u16)((G_N_REG[N_PLSZ] & 0xFCFF) | tmp);

            tmp = (u16)((((u16)scfg[7] << 10) & 0x0C00) | (((u16)scfg[7] << 14) & 0xC000));
            G_N_REG[N_PLSZ] = (u16)((G_N_REG[N_PLSZ] & 0x33FF) | tmp);
        } else if (G_SCL_RA == 1) {
            G_N_REG[N_MPOFR] &= 0xFFF0;
            mpoff_ptr = &G_N_REG[N_MPOFR];
            mpoff_shift = 0;
            mp1 = &G_N_REG[N_MPABRA];

            G_N_REG[N_PLSZ] = (u16)((G_N_REG[N_PLSZ] & 0xFCFF) | (((u16)scfg[3] << 8) & 0x0300));
            G_N_REG[N_PLSZ] = (u16)((G_N_REG[N_PLSZ] & 0xF3FF) | (((u16)scfg[7] << 10) & 0x0C00));
        } else if (G_SCL_RB == 1) {
            G_N_REG[N_MPOFR] &= 0xFF0F;
            mpoff_ptr = &G_N_REG[N_MPOFR];
            mpoff_shift = 4;
            mp1 = &G_N_REG[N_MPABRB];

            G_N_REG[N_PLSZ] = (u16)((G_N_REG[N_PLSZ] & 0xCFFF) | (((u16)scfg[3] << 12) & 0x3000));
            G_N_REG[N_PLSZ] = (u16)((G_N_REG[N_PLSZ] & 0x3FFF) | (((u16)scfg[7] << 14) & 0xC000));
        }
        break;

    case 2: /* RBG1 */
        if (G_SCL_RA == 1 && G_SCL_RB == 2) {
            G_BGON &= 0xFFDF;
            if (scfg[0] != 0) {
                G_BGON |= 0x0020;
            }
            G_N_REG[N_CHCTLA] = (u16)((G_N_REG[N_CHCTLA] & 0xFFFE) | (u16)(scfg[1] & 1));
            G_N_REG[N_PNCN0] = *(u16 *)(scfg + 10);
            G_N_REG[N_PNCN0] = (u16)((G_N_REG[N_PNCN0] & 0x7FFF) | (((u16)scfg[2] << 15) & 0x8000));
            G_N_REG[N_PNCN0] = (u16)((G_N_REG[N_PNCN0] & 0xBFFF) | flip_bit);
            G_N_REG[N_PLSZ] = (u16)((G_N_REG[N_PLSZ] & 0xCFFF) | (((u16)scfg[3] << 12) & 0x3000));
            G_N_REG[N_PLSZ] = (u16)((G_N_REG[N_PLSZ] & 0x3FFF) | (((u16)scfg[7] << 14) & 0xC000));
            G_N_REG[N_CHCTLA] = (u16)((G_N_REG[N_CHCTLA] & 0xFF8F) | (((u16)scfg[5] << 4) & 0x0070));
            G_N_REG[N_CHCTLA] &= 0xFFFD;
            map_pairs = 8;
            G_N_REG[N_MPOFR] &= 0xFF0F;
            mpoff_ptr = &G_N_REG[N_MPOFR];
            mpoff_shift = 4;
            mp1 = &G_N_REG[N_MPABRB];
        }
        break;

    default:
        break;
    }

    plate_addr = (u32 *)(scfg + 12);
    if (scfg[6] == 1) {
        unit = (u16)(((plate_addr[0] - VDP2_VRAM_BASE) >> 17) & 7);
        *mpoff_ptr |= (u16)(unit << mpoff_shift);
    } else {
        if (scfg[2] == 1) {
            unit = (u16)((scfg[1] == 0) ? 0x2000 : 0x0800);
        } else {
            unit = (u16)((scfg[1] == 0) ? 0x4000 : 0x1000);
        }
        map_off = (u16)((((plate_addr[0] - VDP2_VRAM_BASE) / (u32)unit) & 0x01C0) >> 6);
        *mpoff_ptr |= (u16)(map_off << mpoff_shift);
    }

    for (i = 0; i < map_pairs; i++) {
        mp1[i] = (u16)(((plate_addr[i * 2] - VDP2_VRAM_BASE) / (u32)unit) & 0x3F);
        mp1[i] |= (u16)(((((plate_addr[i * 2 + 1] - VDP2_VRAM_BASE) / (u32)unit) & 0x3F) << 8) & 0x3F00);
    }

    if (mp2 != (volatile u16 *)0) {
        *mpoff_ptr &= 0x000F;
        *mpoff_ptr |= (u16)(*mpoff_ptr << 4);
        for (i = 0; i < map_pairs; i++) {
            mp2[i] = (u16)(((plate_addr[i * 2] - VDP2_VRAM_BASE) / (u32)unit) & 0x3F);
            mp2[i] |= (u16)(((((plate_addr[i * 2 + 1] - VDP2_VRAM_BASE) / (u32)unit) & 0x3F) << 8) & 0x3F00);
        }
    }

    if (G_SCL_PROCESS == 0) {
        G_SCL_PROCESS = 1;
    }
}
