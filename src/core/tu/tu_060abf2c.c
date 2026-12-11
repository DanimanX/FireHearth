/* Translation unit tu_060abf2c (0x060ABF2C..0x060AC348, 1052 bytes) */
#include "sh2.h"

extern void FUN_060aeb68(void);
extern void FUN_060ad124(u32 val);

#define G_VDP2_SURF   (*(volatile u32 *)0x060C54D4)
#define G_VDP2_REGS   ((volatile u8  *)0x060C269C)
#define G_LSCR_BUF    ((volatile u32 *)0x060C0D14)
#define G_VCSCR_BUF   ((volatile u32 *)0x060C2514)
#define G_LSCR_DMA    ((volatile u32 *)0x060C2614)
#define G_VCSCR_DMA   ((volatile u32 *)0x060C261C)
#define G_LSCR_CNT    (*(volatile u16 *)0x060C54CC)
#define G_VCSCR_CNT   (*(volatile u16 *)0x060C54CE)
#define G_LSCR_FLAG   (*(volatile u16 *)0x060C54D8)

#define HIGH_WORK_RAM ((u32)0x060C3504)
#define G_060C350C    ((u32 *)0x060C350C)
#define G_060C351C    ((u32 *)0x060C351C)
#define G_060C34E4    ((u16 *)0x060C34E4)
#define G_060C34F8    ((u16 *)0x060C34F8)
#define G_060C34E8    ((u32 *)0x060C34E8)
#define G_060C34F0    ((u32 *)0x060C34F0)
#define G_060C262C    ((u16 *)0x060C262C)
#define G_060C2654    ((u16 *)0x060C2654)
#define G_060C2628    ((u32 *)0x060C2628)
#define G_060C269C    ((u32 *)0x060C269C)
#define G_060C26DC    ((u16 *)0x060C26DC)
#define G_060C26EC    ((u16 *)0x060C26EC)

#define G_060C54D8 (*(volatile u16 *)0x060C54D8)
#define G_060C54D4 (*(volatile u32 *)0x060C54D4)

/* @func 0x060ABF2C DECOMPILED */
/* Configures VDP2 line-scroll and vertical-cell-scroll shadow registers and
 * packs the active line/cell scroll tables into 0x060C0D14 and 0x060C2514
 * when the active scroll surface ID at 0x060C54D4 is 4 (NBG0) or 8 (NBG1). */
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

/* @func 0x060AC10C DECOMPILED */
void FUN_060ac10c(void)
{
    u32 zero;
    u32 mask;
    u32 loop_count;
    u32 loop_limit;
    u32 base_addr;
    u32 offset;
    u32 shifted;
    u32 temp;
    u32 struct_ptr;
    u32 struct2_ptr;
    u32 struct3_ptr;

    FUN_060aeb68();

    zero = 0;

    *(u32 *)HIGH_WORK_RAM = zero;
    *(u32 *)(HIGH_WORK_RAM + 4) = zero;

    G_060C350C[0] = zero;
    G_060C350C[1] = zero;

    G_060C351C[0] = zero;
    G_060C351C[1] = zero;

    G_060C34E4[0] = (u16)zero;
    G_060C34E4[1] = (u16)zero;

    G_060C34F8[0] = (u16)zero;
    G_060C34F8[1] = (u16)zero;

    G_060C34E8[0] = zero;
    G_060C34E8[1] = zero;

    G_060C34F0[0] = zero;
    G_060C34F0[1] = zero;

    FUN_060ad124(zero);

    return;

    /* Second function at 0x060AC178 */

    mask = 0x0000FFFF;
    loop_count = 16;
    loop_limit = 8;

    base_addr = 0x060C262C;
    struct2_ptr = 0x060C2654;

    zero = 0;

    *(u32 *)0x060C2628 = 0x25F80000;

    G_060C262C[0] = (u16)0x00008000;
    G_060C262C[1] = (u16)zero;
    G_060C262C[3] = (u16)zero;
    G_060C262C[6] = (u16)zero;
    G_060C262C[7] = (u16)(0x00008000 >> 2);

    /* Loop 1: fill 8 entries at base_addr + 16 + i*2 */
    offset = 0;
    do {
        shifted = offset << 1;
        offset = offset + 1;
        temp = shifted + 16;
        G_060C262C[temp >> 1] = (u16)zero;
    } while (offset < loop_limit);

    /* Zero out specific word offsets in base_addr */
    *(u16 *)(base_addr + 32) = (u16)zero;
    *(u16 *)(base_addr + 34) = (u16)zero;
    *(u16 *)(base_addr + 36) = (u16)zero;
    *(u16 *)(base_addr + 38) = (u16)zero;

    /* Zero out struct2_ptr (0x060C2654) - 12 words */
    G_060C2654[0] = (u16)zero;
    G_060C2654[1] = (u16)zero;
    G_060C2654[2] = (u16)zero;
    G_060C2654[3] = (u16)zero;
    G_060C2654[4] = (u16)zero;
    G_060C2654[5] = (u16)zero;
    G_060C2654[6] = (u16)zero;
    G_060C2654[7] = (u16)zero;
    G_060C2654[8] = (u16)zero;
    G_060C2654[9] = (u16)zero;
    G_060C2654[10] = (u16)zero;
    G_060C2654[11] = (u16)zero;

    /* Loop 2: fill 8 entries at struct2_ptr + 24 + i*2 */
    offset = 0;
    do {
        shifted = offset << 1;
        offset = offset + 1;
        temp = shifted + 24;
        G_060C2654[temp >> 1] = (u16)zero;
    } while (offset < loop_limit);

    /* Loop 3: fill 16 entries at struct2_ptr + 40 + i*2 */
    offset = 0;
    do {
        shifted = offset << 1;
        offset = offset + 1;
        temp = shifted + 40;
        G_060C2654[temp >> 1] = (u16)zero;
    } while (offset < loop_count);

    /* Zero out struct3_ptr (0x060C269C) */
    struct_ptr = 0x060C269C;
    *(u32 *)(struct_ptr + 0) = zero;
    *(u32 *)(struct_ptr + 4) = zero;
    *(u32 *)(struct_ptr + 8) = 0x00010000;
    *(u32 *)(struct_ptr + 12) = 0x00010000;
    *(u32 *)(struct_ptr + 16) = zero;
    *(u32 *)(struct_ptr + 20) = zero;
    *(u32 *)(struct_ptr + 24) = 0x00010000;
    *(u32 *)(struct_ptr + 28) = 0x00010000;
    *(u16 *)(struct_ptr + 32) = (u16)zero;
    *(u16 *)(struct_ptr + 34) = (u16)zero;
    *(u16 *)(struct_ptr + 36) = (u16)zero;
    *(u16 *)(struct_ptr + 38) = (u16)zero;
    *(u16 *)(struct_ptr + 40) = (u16)zero;
    *(u16 *)(struct_ptr + 42) = (u16)zero;
    *(u32 *)(struct_ptr + 44) = zero;
    *(u32 *)(struct_ptr + 48) = zero;
    *(u32 *)(struct_ptr + 52) = zero;
    *(u32 *)(struct_ptr + 56) = zero;
    *(u32 *)(struct_ptr + 60) = zero;

    /* Zero out struct4_ptr (0x060C26DC) */
    struct3_ptr = 0x060C26DC;
    G_060C26DC[0] = (u16)zero;
    G_060C26DC[1] = (u16)zero;
    G_060C26DC[2] = (u16)zero;
    G_060C26DC[3] = (u16)zero;
    *(u16 *)(struct3_ptr + 8) = (u16)zero;
    G_060C26DC[5] = (u16)zero;
    *(u32 *)(struct3_ptr + 12) = zero;

    /* Zero out struct5_ptr (0x060C26EC) */
    *(u16 *)(0x060C26EC) = (u16)zero;
    *(u16 *)(0x060C26EC + 2) = (u16)zero;
    *(u16 *)(0x060C26EC + 4) = (u16)zero;
    *(u16 *)(0x060C26EC + 6) = (u16)zero;
}

/* @func 0x060AC318 DECOMPILED */
void FUN_060ac318(u32 a0)
{
    if (G_060C54D8 == 1)
        G_060C54D8 = 0;
    G_060C54D4 = a0;       /* storer in the rts delay slot */
}

/* @func 0x060AC32C DECOMPILED */
/* One-shot flag: if the halfword in High Work RAM is zero it is set to one. */
void FUN_060ac32c(void)
{
    u16 v = G_060C54D8;

    if (v == 0)
        G_060C54D8 = 1;
}
