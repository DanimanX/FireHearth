/* ROM 0x060ABF2C */
// @func 0x060ABF2C DECOMPILED
#include "sh2.h"

/* Configures VDP2 line-scroll and vertical-cell-scroll shadow registers and
 * packs the active line/cell scroll tables into 0x060C0D14 and 0x060C2514
 * when the active scroll surface ID at 0x060C54D4 is 4 (NBG0) or 8 (NBG1). */
#define G_VDP2_SURF   (*(volatile u32 *)0x060C54D4)
#define G_VDP2_REGS   ((volatile u8  *)0x060C269C)
#define G_LSCR_BUF    ((volatile u32 *)0x060C0D14)
#define G_VCSCR_BUF   ((volatile u32 *)0x060C2514)
#define G_LSCR_DMA    ((volatile u32 *)0x060C2614)
#define G_VCSCR_DMA   ((volatile u32 *)0x060C261C)
#define G_LSCR_CNT    (*(volatile u16 *)0x060C54CC)
#define G_VCSCR_CNT   (*(volatile u16 *)0x060C54CE)
#define G_LSCR_FLAG   (*(volatile u16 *)0x060C54D8)

void FUN_060abf2c(const u8 *param)
{
    u32 surf;
    u16 ctl;
    volatile u32 *lsta_ptr;
    volatile u32 *vcsta_ptr;
    u16 step;
    u16 i;
    u16 out_cnt;
    u32 base_off;

    surf = G_VDP2_SURF;
    if (surf != 8 && surf != 4) {
        return;
    }

    ctl = (u16)((param[3] & 1)
              | (((u32)param[2] << 1) & 2)
              | (((u32)param[1] << 2) & 4)
              | (((u32)param[0] << 3) & 8)
              | (((u32)param[4] << 4) & 48));

    vcsta_ptr = (volatile u32 *)(G_VDP2_REGS + 44);
    if (G_VDP2_SURF == 8) {
        ctl = (u16)(((u32)ctl << 8) & 0xFF00);
        lsta_ptr = (volatile u32 *)(G_VDP2_REGS + 52);
    } else {
        lsta_ptr = (volatile u32 *)(G_VDP2_REGS + 48);
    }

    *(volatile u16 *)(G_VDP2_REGS + 42) = ctl;

    G_LSCR_DMA[0] = *(const u32 *)(param + 8);
    G_LSCR_DMA[1] = 0x060C0D14;
    G_VCSCR_DMA[0] = *(const u32 *)(param + 12);
    G_VCSCR_DMA[1] = 0x060C2514;

    *lsta_ptr = (*(const u32 *)(param + 8) >> 1) & 0x0007FFFF;
    *vcsta_ptr = (*(const u32 *)(param + 12) >> 1) & 0x0007FFFF;

    step = 0;
    if (param[4] == 0) {
        step = 1;
    }
    if (param[4] == 1) {
        step = 2;
    }
    if (param[4] == 2) {
        step = 4;
    }
    if (param[4] == 3) {
        step = 8;
    }

    out_cnt = 0;
    i = 0;
    do {
        base_off = (u32)(s16)(i * 12);
        if (param[2] != 0) {
            G_LSCR_BUF[out_cnt] = *(const u32 *)(param + 16 + base_off);
            out_cnt++;
        }
        if (param[1] != 0) {
            G_LSCR_BUF[out_cnt] = *(const u32 *)(param + 16 + base_off + 4);
            out_cnt++;
        }
        if (param[0] != 0) {
            G_LSCR_BUF[out_cnt] = *(const u32 *)(param + 16 + base_off + 8);
            out_cnt++;
        }
        i = (u16)(i + step);
    } while (i < 512);

    G_LSCR_CNT = out_cnt;

    out_cnt = 0;
    i = 0;
    do {
        if (param[3] != 0) {
            G_VCSCR_BUF[out_cnt] = *(const u32 *)(param + 0x1810 + (u32)i * 4);
            out_cnt++;
        }
        i++;
    } while (i < 64);

    G_VCSCR_CNT = out_cnt;
    G_LSCR_FLAG = 2;
}
