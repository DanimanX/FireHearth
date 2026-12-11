/* Translation unit tu_060aa95c (0x060AA95C..0x060ABE50, 5364 bytes) */
#include "sh2.h"

extern s32 FUN_060ad176(void);

#define G_060C0CB0 (*(u32 *)0x060C0CB0)
#define G_060C0CAC (*(u32 *)0x060C0CAC)
#define G_060C0CE8 (*(u32 *)0x060C0CE8)
#define G_060C0CE4 (*(u32 *)0x060C0CE4)
#define G_060C0CA4 (*(u32 *)0x060C0CA4)
#define G_060C0CFC (*(u32 *)0x060C0CFC)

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

typedef void (*sys_chgsysck_fn)(u32);

typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 f09;
    u8 f0a;
    u8 f0b;
    u8 f0c;
    u8 f0d;
    u8 f0e;
} Rec060aad90;

s32 FUN_060aa9a6(u8 *ctx);

/* @func 0x060AA95C DECOMPILED */
/* Collects six work-RAM pointers into a local table, runs the worker on it
   and, when the worker reports a zero status byte, runs it once more. */
u32 FUN_060aa95c(void)
{
    u32 *work_pointers[6];
    u32 status;
    u32 status_byte;

    work_pointers[0] = (u32 *)G_060C0CB0;
    work_pointers[1] = (u32 *)G_060C0CAC;
    work_pointers[2] = (u32 *)G_060C0CE8;
    work_pointers[3] = (u32 *)G_060C0CE4;
    work_pointers[4] = (u32 *)G_060C0CA4;
    work_pointers[5] = (u32 *)G_060C0CFC;

    status = (u32)FUN_060aa9a6((u8 *)work_pointers);
    status_byte = status & 0xFFu;

    if (status_byte != 0u)
        return status_byte;

    return (u32)FUN_060aa9a6((u8 *)work_pointers);
}

/* @func 0x060AA9A6 DECOMPILED */
s32 FUN_060aa9a6(u8 *ctx)
{
    u8 *dst_hdr;
    u8 *src_hdr;
    s32 dst_cnt;
    s32 src_cnt;
    s32 skip;
    s32 copy_cnt;
    s32 fill_cnt;
    s32 dst_idx;
    s32 src_idx;
    s32 stride;
    s32 k;
    u8 *dst_p;
    u8 *src_p;

    if (*(s32 *)(ctx + 20) <= 0) {
        dst_hdr = *(u8 **)(ctx + 8);
        src_hdr = *(u8 **)(ctx + 12);
        dst_hdr[0] = src_hdr[0];
        dst_hdr[1] = src_hdr[1];
    } else {
        *(s32 *)(ctx + 20) -= 1;
    }

    dst_hdr = *(u8 **)(ctx + 8);
    src_hdr = *(u8 **)(ctx + 12);
    dst_cnt = (s32)dst_hdr[1];
    skip = *(s32 *)(ctx + 16);

    if (dst_cnt <= skip) {
        copy_cnt = 0;
        fill_cnt = 0;
        src_cnt = (s32)src_hdr[1];
        dst_idx = dst_cnt;
        src_idx = src_cnt;
        *(s32 *)(ctx + 16) = skip - dst_cnt;
    } else {
        src_cnt = (s32)src_hdr[1];
        dst_idx = skip;
        if (dst_cnt <= src_cnt) {
            copy_cnt = dst_cnt - skip;
            fill_cnt = 0;
            src_idx = skip;
        } else if (src_cnt <= skip) {
            copy_cnt = 0;
            fill_cnt = dst_cnt - skip;
            src_idx = src_cnt;
        } else {
            copy_cnt = src_cnt - skip;
            fill_cnt = dst_cnt - src_cnt;
            src_idx = skip;
        }
        *(s32 *)(ctx + 16) = 0;
    }

    while (copy_cnt > 0) {
        stride = (s32)*(u8 *)0x060C0C9C + 2;
        dst_p = *(u8 **)(ctx + 0) + (dst_idx * stride);
        src_p = *(u8 **)(ctx + 4) + (src_idx * stride);
        dst_p[0] = src_p[0];
        dst_p[1] = src_p[1];

        for (k = 0; k < (s32)*(u8 *)0x060C0C9C; k++) {
            stride = (s32)*(u8 *)0x060C0C9C + 2;
            dst_p = *(u8 **)(ctx + 0) + (dst_idx * stride) + k + 2;
            src_p = *(u8 **)(ctx + 4) + (src_idx * stride) + k + 2;
            *dst_p = *src_p;
        }

        *(s32 *)0x060C0CA4 += 1;
        if (*(s32 *)0x060C0CA4 >= (s32)*(u16 *)0x060C0C9A) {
            return 0;
        }
        src_idx++;
        dst_idx++;
        copy_cnt--;
    }

    while (fill_cnt > 0) {
        stride = (s32)*(u8 *)0x060C0C9C + 2;
        dst_p = *(u8 **)(ctx + 0) + (dst_idx * stride);
        dst_p[0] = 0xF0;
        dst_p[1] = 15;

        *(s32 *)0x060C0CA4 += 1;
        if (*(s32 *)0x060C0CA4 >= (s32)*(u16 *)0x060C0C9A) {
            return 0;
        }
        dst_idx++;
        fill_cnt--;
    }

    stride = (s32)*(u8 *)0x060C0C9C + 2;
    *(u8 **)(ctx + 0) += (s32)(*(u8 **)(ctx + 8))[1] * stride;
    *(u8 **)(ctx + 4) += (s32)(*(u8 **)(ctx + 12))[1] * stride;
    *(u8 **)(ctx + 8) += 2;
    *(u8 **)(ctx + 12) += 2;
    return 1;
}

/* @func 0x060AABDC DECOMPILED */
void FUN_060aabdc(u8 interlace, u8 vres, u8 hres)
{
    volatile u16 *disp_x;
    volatile u16 *disp_y;
    volatile u16 *tvmd;
    sys_chgsysck_fn *chgsysck;
    u32 cur_clk;

    disp_x = (volatile u16 *)0x060C54DA;
    disp_y = (volatile u16 *)0x060C54DC;
    tvmd = (volatile u16 *)0x060C262C;
    chgsysck = (sys_chgsysck_fn *)0x06000320;
    cur_clk = *(volatile u32 *)0x06000324;

    *tvmd = (u16)(*tvmd & 0xFFCF);
    switch (vres) {
    case 0:
        *disp_y = 224;
        break;
    case 1:
        *disp_y = 240;
        *tvmd = (u16)(*tvmd | 0x0010);
        break;
    case 2:
        *disp_y = 256;
        *tvmd = (u16)(*tvmd | 0x0020);
        break;
    default:
        break;
    }

    *tvmd = (u16)(*tvmd & 0xFF3F);
    switch (interlace) {
    case 0:
        break;
    case 2:
        *tvmd = (u16)(*tvmd | 0x0080);
        break;
    case 3:
        *disp_y = (u16)(*disp_y + *disp_y);
        *tvmd = (u16)(*tvmd | 0x00C0);
        break;
    default:
        break;
    }

    *tvmd = (u16)(*tvmd & 0xFFF0);
    switch (hres) {
    case 0:
        if (cur_clk != 0) {
            (*chgsysck)(0);
        }
        *disp_x = 320;
        break;
    case 1:
        if (cur_clk != 1) {
            (*chgsysck)(1);
        }
        *disp_x = 352;
        *tvmd = (u16)(*tvmd | 1);
        break;
    case 2:
        if (cur_clk != 0) {
            (*chgsysck)(0);
        }
        *disp_x = 640;
        *tvmd = (u16)(*tvmd | 2);
        break;
    case 3:
        if (cur_clk != 1) {
            (*chgsysck)(1);
        }
        *disp_x = 704;
        *tvmd = (u16)(*tvmd | 3);
        break;
    case 4:
        if (cur_clk != 0) {
            (*chgsysck)(0);
        }
        *disp_x = 320;
        *disp_y = 480;
        *tvmd = (u16)(*tvmd | 4);
        break;
    case 5:
        if (cur_clk != 1) {
            (*chgsysck)(1);
        }
        *disp_x = 352;
        *disp_y = 480;
        *tvmd = (u16)(*tvmd | 5);
        break;
    case 6:
        if (cur_clk != 0) {
            (*chgsysck)(0);
        }
        *disp_x = 640;
        *disp_y = 480;
        *tvmd = (u16)(*tvmd | 6);
        break;
    case 7:
        if (cur_clk != 1) {
            (*chgsysck)(1);
        }
        *disp_x = 704;
        *disp_y = 480;
        *tvmd = (u16)(*tvmd | 7);
        break;
    default:
        break;
    }

    if (*(volatile u16 *)0x060C54D8 == 0) {
        *(volatile u16 *)0x060C54D8 = 1;
    }
}

/* @func 0x060AAD90 DECOMPILED */
/* Zeroes a 15-byte record: two longs at +0/+4 and seven bytes at +8..+0xE. */
void FUN_060aad90(Rec060aad90 *p)
{
    p->f00 = 0;
    p->f04 = 0;
    p->f08 = 0;
    p->f09 = 0;
    p->f0a = 0;
    p->f0b = 0;
    p->f0c = 0;
    p->f0d = 0;
    p->f0e = 0;
}

/* @func 0x060AADB4 DECOMPILED */
void FUN_060aadb4(u8 *cfg)
{
    u32 *coeff_addr;
    u16 *ramcontrl;
    u16 *k_contrl;
    s32 *coeff_off;
    u8 count;
    u8 first_bank;
    u16 val;

    coeff_addr = (u32 *)0x060C34E8;
    ramcontrl = (u16 *)0x060C263A; /* 0x060C262C + 14 */
    k_contrl = (u16 *)0x060C26E2;  /* 0x060C26DC + 6 */
    coeff_off = (s32 *)0x060C34F0;

    coeff_addr[0] = 0;
    coeff_addr[1] = 0;

    coeff_off[0] = *(s32 *)(cfg + 0);
    coeff_off[1] = *(s32 *)(cfg + 4);

    *ramcontrl &= 0x7FFFU;

    if (cfg[8] == 1) {
        *ramcontrl |= 0x0100U;
    } else {
        *ramcontrl &= 0xFEFFU;
    }

    if (cfg[9] == 1) {
        *ramcontrl |= 0x0200U;
    } else {
        *ramcontrl &= 0xFDFFU;
    }

    count = 0;
    first_bank = 0;

    /* Bank A0 */
    if (cfg[10] < 4) {
        *ramcontrl = (u16)((*ramcontrl & 0xFFFCU) | (u16)cfg[10]);
        if (cfg[10] == 1) {
            if (coeff_off[0] != 0) {
                *ramcontrl &= 0xFFFCU;
            } else {
                first_bank = 1;
            }
            *k_contrl &= 0xFF00U;
            coeff_addr[0] = (u32)coeff_off[0] + 0x25E00000U;
            count = 1;
        }
    } else if (cfg[10] == 4) {
        *k_contrl &= 0x00FFU;
        coeff_addr[1] = (u32)coeff_off[1] + 0x25E00000U;
    }

    /* Bank A1 */
    if (cfg[11] < 4) {
        *ramcontrl = (u16)((*ramcontrl & 0xFFF3U) | ((u16)cfg[11] << 2));
        if (cfg[11] == 1) {
            if (count == 0) {
                if (coeff_off[0] != 0) {
                    *ramcontrl &= 0xFFF3U;
                } else {
                    first_bank = 2;
                }
                *k_contrl &= 0xFF00U;
                *k_contrl |= 0x0001U;
                coeff_addr[0] = (u32)coeff_off[0] + 0x25E20000U;
                count = 1;
            } else {
                if (coeff_off[1] != 0) {
                    *ramcontrl &= 0xFFF3U;
                }
                *k_contrl &= 0x00FFU;
                *k_contrl |= 0x0100U;
                coeff_addr[1] = (u32)coeff_off[1] + 0x25E20000U;
                count++;
            }
        }
    } else if (cfg[11] == 4) {
        *k_contrl &= 0x00FFU;
        *k_contrl |= 0x0100U;
        coeff_addr[1] = (u32)coeff_off[1] + 0x25E20000U;
    }

    /* Bank B0 */
    if (cfg[12] < 4) {
        *ramcontrl = (u16)((*ramcontrl & 0xFFCFU) | ((u16)cfg[12] << 4));
        if (cfg[12] == 1) {
            if (count == 0) {
                if (coeff_off[0] != 0) {
                    *ramcontrl &= 0xFFCFU;
                } else {
                    first_bank = 3;
                }
                *k_contrl &= 0xFF00U;
                *k_contrl |= 0x0002U;
                coeff_addr[0] = (u32)coeff_off[0] + 0x25E40000U;
                count = 1;
            } else {
                if (coeff_off[1] != 0) {
                    *ramcontrl &= 0xFFCFU;
                }
                *k_contrl &= 0x00FFU;
                *k_contrl |= 0x0200U;
                count++;
                coeff_addr[1] = (u32)coeff_off[1] + 0x25E40000U;
            }
        }
    } else if (cfg[12] == 4) {
        if (coeff_off[1] != 0) {
            *k_contrl &= 0x00FFU;
            *k_contrl |= 0x0200U;
            coeff_addr[1] = (u32)coeff_off[1] + 0x25E40000U;
        }
    }

    /* Bank B1 */
    if (cfg[13] < 4) {
        *ramcontrl = (u16)((*ramcontrl & 0xFF3FU) | ((u16)cfg[13] << 6));
        if (cfg[13] == 1) {
            if (count == 0) {
                if (coeff_off[0] != 0) {
                    *ramcontrl &= 0xFF3FU;
                } else {
                    first_bank = 4;
                }
                *k_contrl &= 0xFF00U;
                *k_contrl |= 0x0003U;
                coeff_addr[0] = (u32)coeff_off[0] + 0x25E60000U;
            } else {
                if (coeff_off[1] != 0) {
                    *ramcontrl &= 0xFF3FU;
                }
                *k_contrl &= 0x00FFU;
                *k_contrl |= 0x0300U;
                coeff_addr[1] = (u32)coeff_off[1] + 0x25E60000U;
            }
        }
    } else if (cfg[13] == 4) {
        if (coeff_off[1] != 0) {
            *k_contrl &= 0x00FFU;
            *k_contrl |= 0x0300U;
            coeff_addr[1] = (u32)coeff_off[1] + 0x25E60000U;
        }
    }

    if (coeff_addr[1] != 0) {
        return;
    }

    if (cfg[14] == 1 && coeff_addr[0] == 0 && FUN_060ad176() == 1) {
        *ramcontrl |= 0x8000U;
        coeff_addr[0] = 0x25F00800U;
        return;
    }

    if (coeff_addr[0] != 0 && *(u8 *)0x060C34FD != 0) {
        if (coeff_off[1] == 0) {
            coeff_off[1] = coeff_off[0] + 1024;
        }
        if (coeff_off[0] == 0) {
            coeff_off[0] = -1;
        }
        coeff_addr[1] = (u32)coeff_off[1] + coeff_addr[0];
        val = *k_contrl;
        *k_contrl = (u16)((val & 0x00FFU) | (val << 8));
        switch (first_bank) {
        case 1:
            *ramcontrl &= 0xFFFCU;
            break;
        case 2:
            *ramcontrl &= 0xFFF3U;
            break;
        case 3:
            *ramcontrl &= 0xFFCFU;
            break;
        case 4:
            *ramcontrl &= 0xFF3FU;
            break;
        default:
            break;
        }
        return;
    }

    if (coeff_addr[0] == 0) {
        if (coeff_off[0] != 0 && *(u8 *)0x060C34FC != 0) {
            *k_contrl &= 0xFF00U;
            *k_contrl |= (u16)(coeff_off[0] / 0x20000);
            coeff_addr[0] = (u32)coeff_off[0] + 0x25E00000U;
        }
        if (coeff_off[1] != 0 && *(u8 *)0x060C34FD != 0) {
            *k_contrl &= 0x00FFU;
            *k_contrl |= (u16)((u16)(coeff_off[1] / 0x20000) << 8);
            coeff_addr[1] = (u32)coeff_off[1] + 0x25E00000U;
        }
    }
}

/* @func 0x060AB2E8 DECOMPILED */
/* Clears a 16-slot descriptor: the 8 bytes at +0..+7, the byte at +10 and the
 * 16 longs starting at +12. */
void FUN_060ab2e8(u8 *p)
{
    u8 i;

    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[8] = 0;
    p[7] = 0;
    *(u16 *)(p + 10) = 0;

    for (i = 0; i < 16; i++)
        *(u32 *)(p + 12 + (u32)i * 4) = 0;
}

/* @func 0x060AB330 DECOMPILED */
/* Configures a VDP2 scroll screen (RBG0, RBG1, NBG0..NBG3) from a scroll
 * configuration descriptor into the VDP2 shadow registers, then computes map
 * offset and plane address entries from the VRAM plane addresses.
 *
 * Screen IDs (sclnum):
 *   1  = RBG0, 2  = RBG1, 4  = NBG0, 8  = NBG1, 16 = NBG2, 32 = NBG3 */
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
