/* Translation unit tu_060aa95c (0x060AA95C..0x060ABE50, 5364 bytes) */
#include "sh2.h"

extern s32 FUN_060ad176(void);

#define G_060C0CB0 (*(u32 *)0x060C0CB0)
#define G_060C0CAC (*(u32 *)0x060C0CAC)
#define G_060C0CE8 (*(u32 *)0x060C0CE8)
#define G_060C0CE4 (*(u32 *)0x060C0CE4)
#define G_060C0CA4 (*(u32 *)0x060C0CA4)
#define G_060C0CFC (*(u32 *)0x060C0CFC)

typedef struct {
    u16 tvmd;
    u16 pad02[6];
    u16 ramcontrl;
    u16 pad10[8];
    u16 bgon;
} SclSReg;

typedef struct {
    u16 chctla;
    u16 chctlb;
    u16 pad04[2];
    u16 pncn0;
    u16 pncn1;
    u16 pncn2;
    u16 pncn3;
    u16 pncr;
    u16 plsz;
    u16 mpofn;
    u16 mpofr;
    u16 mpabn0[2];
    u16 mpabn1[2];
    u16 mpabn2[2];
    u16 mpabn3[2];
    u16 mpabra[8];
    u16 mpabrb[8];
} SclNReg;

typedef struct {
    u16 pad00[3];
    u16 k_contrl;
} SclRReg;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u16 f0a;
    u32 plate_addr[16];
} SclScfg;

#define G_S_REG       ((volatile SclSReg *)0x060C262C)
#define G_N_REG       ((volatile SclNReg *)0x060C2654)
#define G_R_REG       ((volatile SclRReg *)0x060C26DC)
#define G_BGON        (G_S_REG->bgon)
#define G_SCL_RA      (*(volatile u8  *)0x060C34FC)
#define G_SCL_RB      (*(volatile u8  *)0x060C34FD)
#define G_SCL_PROCESS (*(volatile u16 *)0x060C54D8)

#define VDP2_VRAM_BASE 0x25E00000UL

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

#define G_060C0C9A (*(volatile u16 *)0x060C0C9A)
#define G_060C0C9C (*(volatile u8  *)0x060C0C9C)
#define G_060C0CA4_V (*(volatile s32 *)0x060C0CA4)

typedef struct {
    u8 *dst;
    u8 *src;
    u8 *dst_hdr;
    u8 *src_hdr;
    s32 skip;
    s32 delay;
} Ctx060aa9a6;

u8 FUN_060aa9a6(u8 *ctx);

/* @func 0x060AA95C DECOMPILED */
/* Collects six work-RAM pointers into a local table, runs the worker on it
   and, when the worker reports a non-zero status byte, runs it once more. */
void FUN_060aa95c(void)
{
    u32 *work_pointers[6];

    work_pointers[0] = (u32 *)G_060C0CB0;
    work_pointers[1] = (u32 *)G_060C0CAC;
    work_pointers[2] = (u32 *)G_060C0CE8;
    work_pointers[3] = (u32 *)G_060C0CE4;
    work_pointers[4] = (u32 *)G_060C0CA4;
    work_pointers[5] = (u32 *)G_060C0CFC;

    if (FUN_060aa9a6((u8 *)work_pointers) != 0) {
        FUN_060aa9a6((u8 *)work_pointers);
    }
}

/* @func 0x060AA9A6 DECOMPILED */
u8 FUN_060aa9a6(u8 *ctx_raw)
{
    Ctx060aa9a6 *ctx = (Ctx060aa9a6 *)ctx_raw;
    s32 copy_cnt;
    s32 fill_cnt;
    s32 dst_idx;
    s32 src_idx;
    s32 k;

    if (ctx->delay <= 0) {
        ctx->dst_hdr[0] = ctx->src_hdr[0];
        ctx->dst_hdr[1] = ctx->src_hdr[1];
    } else {
        ctx->delay -= 1;
    }

    if ((s32)ctx->dst_hdr[1] <= ctx->skip) {
        copy_cnt = 0;
        fill_cnt = 0;
        dst_idx = (s32)ctx->dst_hdr[1];
        src_idx = (s32)ctx->src_hdr[1];
        ctx->skip -= (s32)ctx->dst_hdr[1];
    } else {
        dst_idx = ctx->skip;
        if ((s32)ctx->dst_hdr[1] <= (s32)ctx->src_hdr[1]) {
            copy_cnt = (s32)ctx->dst_hdr[1] - ctx->skip;
            fill_cnt = 0;
            src_idx = ctx->skip;
        } else if ((s32)ctx->src_hdr[1] <= ctx->skip) {
            copy_cnt = 0;
            fill_cnt = (s32)ctx->dst_hdr[1] - ctx->skip;
            src_idx = (s32)ctx->src_hdr[1];
        } else {
            copy_cnt = (s32)ctx->src_hdr[1] - ctx->skip;
            fill_cnt = (s32)ctx->dst_hdr[1] - (s32)ctx->src_hdr[1];
            src_idx = ctx->skip;
        }
        ctx->skip = 0;
    }

    while (copy_cnt > 0) {
        ctx->dst[dst_idx * ((s32)G_060C0C9C + 2) + 0] = ctx->src[src_idx * ((s32)G_060C0C9C + 2) + 0];
        ctx->dst[dst_idx * ((s32)G_060C0C9C + 2) + 1] = ctx->src[src_idx * ((s32)G_060C0C9C + 2) + 1];

        for (k = 0; k < (s32)G_060C0C9C; k++) {
            ctx->dst[dst_idx * ((s32)G_060C0C9C + 2) + k + 2] = ctx->src[src_idx * ((s32)G_060C0C9C + 2) + k + 2];
        }

        G_060C0CA4_V += 1;
        if (G_060C0CA4_V >= (s32)G_060C0C9A) {
            return 0;
        }
        src_idx++;
        dst_idx++;
        copy_cnt--;
    }

    while (fill_cnt > 0) {
        ctx->dst[dst_idx * ((s32)G_060C0C9C + 2) + 0] = 0xF0;
        ctx->dst[dst_idx * ((s32)G_060C0C9C + 2) + 1] = 15;

        G_060C0CA4_V += 1;
        if (G_060C0CA4_V >= (s32)G_060C0C9A) {
            return 0;
        }
        dst_idx++;
        fill_cnt--;
    }

    ctx->dst += (s32)ctx->dst_hdr[1] * ((s32)G_060C0C9C + 2);
    ctx->src += (s32)ctx->src_hdr[1] * ((s32)G_060C0C9C + 2);
    ctx->dst_hdr += 2;
    ctx->src_hdr += 2;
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
    volatile u32 *coeff_addr;
    volatile s32 *coeff_off;
    u8 count;
    u8 first_bank;
    u16 val;

    coeff_addr = (volatile u32 *)0x060C34E8;
    coeff_off = (volatile s32 *)0x060C34F0;

    coeff_addr[0] = 0;
    coeff_addr[1] = 0;

    coeff_off[0] = *(s32 *)(cfg + 0);
    coeff_off[1] = *(s32 *)(cfg + 4);

    G_S_REG->ramcontrl &= 0x7FFFU;

    if (cfg[8] == 1) {
        G_S_REG->ramcontrl |= 0x0100U;
    } else {
        G_S_REG->ramcontrl &= 0xFEFFU;
    }

    if (cfg[9] == 1) {
        G_S_REG->ramcontrl |= 0x0200U;
    } else {
        G_S_REG->ramcontrl &= 0xFDFFU;
    }

    count = 0;
    first_bank = 0;

    /* Bank A0 */
    if (cfg[10] < 4) {
        G_S_REG->ramcontrl = (u16)((G_S_REG->ramcontrl & 0xFFFCU) | (u16)cfg[10]);
        if (cfg[10] == 1) {
            if (coeff_off[0] != 0) {
                G_S_REG->ramcontrl &= 0xFFFCU;
            } else {
                first_bank = 1;
            }
            G_R_REG->k_contrl &= 0xFF00U;
            coeff_addr[0] = (u32)coeff_off[0] + 0x25E00000U;
            count = 1;
        }
    } else if (cfg[10] == 4) {
        G_R_REG->k_contrl &= 0x00FFU;
        coeff_addr[1] = (u32)coeff_off[1] + 0x25E00000U;
    }

    /* Bank A1 */
    if (cfg[11] < 4) {
        G_S_REG->ramcontrl = (u16)((G_S_REG->ramcontrl & 0xFFF3U) | ((u16)cfg[11] << 2));
        if (cfg[11] == 1) {
            if (count == 0) {
                if (coeff_off[0] != 0) {
                    G_S_REG->ramcontrl &= 0xFFF3U;
                } else {
                    first_bank = 2;
                }
                G_R_REG->k_contrl &= 0xFF00U;
                G_R_REG->k_contrl |= 0x0001U;
                coeff_addr[0] = (u32)coeff_off[0] + 0x25E20000U;
                count = 1;
            } else {
                if (coeff_off[1] != 0) {
                    G_S_REG->ramcontrl &= 0xFFF3U;
                }
                G_R_REG->k_contrl &= 0x00FFU;
                G_R_REG->k_contrl |= 0x0100U;
                coeff_addr[1] = (u32)coeff_off[1] + 0x25E20000U;
                count++;
            }
        }
    } else if (cfg[11] == 4) {
        G_R_REG->k_contrl &= 0x00FFU;
        G_R_REG->k_contrl |= 0x0100U;
        coeff_addr[1] = (u32)coeff_off[1] + 0x25E20000U;
    }

    /* Bank B0 */
    if (cfg[12] < 4) {
        G_S_REG->ramcontrl = (u16)((G_S_REG->ramcontrl & 0xFFCFU) | ((u16)cfg[12] << 4));
        if (cfg[12] == 1) {
            if (count == 0) {
                if (coeff_off[0] != 0) {
                    G_S_REG->ramcontrl &= 0xFFCFU;
                } else {
                    first_bank = 3;
                }
                G_R_REG->k_contrl &= 0xFF00U;
                G_R_REG->k_contrl |= 0x0002U;
                coeff_addr[0] = (u32)coeff_off[0] + 0x25E40000U;
                count = 1;
            } else {
                if (coeff_off[1] != 0) {
                    G_S_REG->ramcontrl &= 0xFFCFU;
                }
                G_R_REG->k_contrl &= 0x00FFU;
                G_R_REG->k_contrl |= 0x0200U;
                count++;
                coeff_addr[1] = (u32)coeff_off[1] + 0x25E40000U;
            }
        }
    } else if (cfg[12] == 4) {
        if (coeff_off[1] != 0) {
            G_R_REG->k_contrl &= 0x00FFU;
            G_R_REG->k_contrl |= 0x0200U;
            coeff_addr[1] = (u32)coeff_off[1] + 0x25E40000U;
        }
    }

    /* Bank B1 */
    if (cfg[13] < 4) {
        G_S_REG->ramcontrl = (u16)((G_S_REG->ramcontrl & 0xFF3FU) | ((u16)cfg[13] << 6));
        if (cfg[13] == 1) {
            if (count == 0) {
                if (coeff_off[0] != 0) {
                    G_S_REG->ramcontrl &= 0xFF3FU;
                } else {
                    first_bank = 4;
                }
                G_R_REG->k_contrl &= 0xFF00U;
                G_R_REG->k_contrl |= 0x0003U;
                coeff_addr[0] = (u32)coeff_off[0] + 0x25E60000U;
            } else {
                if (coeff_off[1] != 0) {
                    G_S_REG->ramcontrl &= 0xFF3FU;
                }
                G_R_REG->k_contrl &= 0x00FFU;
                G_R_REG->k_contrl |= 0x0300U;
                coeff_addr[1] = (u32)coeff_off[1] + 0x25E60000U;
            }
        }
    } else if (cfg[13] == 4) {
        if (coeff_off[1] != 0) {
            G_R_REG->k_contrl &= 0x00FFU;
            G_R_REG->k_contrl |= 0x0300U;
            coeff_addr[1] = (u32)coeff_off[1] + 0x25E60000U;
        }
    }

    if (coeff_addr[1] != 0) {
        return;
    }

    if (cfg[14] == 1 && coeff_addr[0] == 0 && FUN_060ad176() == 1) {
        G_S_REG->ramcontrl |= 0x8000U;
        coeff_addr[0] = 0x25F00800U;
        return;
    }

    if (coeff_addr[0] != 0 && G_SCL_RB != 0) {
        if (coeff_off[1] == 0) {
            coeff_off[1] = coeff_off[0] + 1024;
        }
        if (coeff_off[0] == 0) {
            coeff_off[0] = -1;
        }
        coeff_addr[1] = (u32)coeff_off[1] + coeff_addr[0];
        val = G_R_REG->k_contrl;
        G_R_REG->k_contrl = (u16)((val & 0x00FFU) | (val << 8));
        switch (first_bank) {
        case 1:
            G_S_REG->ramcontrl &= 0xFFFCU;
            break;
        case 2:
            G_S_REG->ramcontrl &= 0xFFF3U;
            break;
        case 3:
            G_S_REG->ramcontrl &= 0xFFCFU;
            break;
        case 4:
            G_S_REG->ramcontrl &= 0xFF3FU;
            break;
        default:
            break;
        }
        return;
    }

    if (coeff_addr[0] == 0) {
        if (coeff_off[0] != 0 && G_SCL_RA != 0) {
            G_R_REG->k_contrl &= 0xFF00U;
            G_R_REG->k_contrl |= (u16)(coeff_off[0] / 0x20000);
            coeff_addr[0] = (u32)coeff_off[0] + 0x25E00000U;
        }
        if (coeff_off[1] != 0 && G_SCL_RB != 0) {
            G_R_REG->k_contrl &= 0x00FFU;
            G_R_REG->k_contrl |= (u16)((u16)(coeff_off[1] / 0x20000) << 8);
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
void FUN_060ab330(u16 sclnum, SclScfg *scfg)
{
    volatile SclSReg *s_reg = G_S_REG;
    volatile SclNReg *n_reg = G_N_REG;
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
    mpoff_ptr = &n_reg->mpofn;
    mp1 = n_reg->mpabn0;
    mpoff_shift = 0;
    map_pairs = 0;

    flip_bit = (u16)(((u16)scfg->f08 << 14) & 0x4000);

    switch (sclnum) {
    case 4: /* NBG0 */
        s_reg->bgon &= 0xFFFE;
        s_reg->bgon |= (u16)(scfg->f00 & 1);
        n_reg->chctla &= 0xFFFE;
        n_reg->chctla |= (u16)(scfg->f01 & 1);
        n_reg->pncn0 = scfg->f0a;
        n_reg->pncn0 &= 0x7FFF;
        n_reg->pncn0 |= (u16)(((u16)scfg->f02 << 15) & 0x8000);
        n_reg->pncn0 &= 0xBFFF;
        n_reg->pncn0 |= flip_bit;
        n_reg->plsz &= 0xFFFC;
        n_reg->plsz |= (u16)(scfg->f03 & 3);
        n_reg->chctla &= 0xFFF3;
        n_reg->chctla |= (u16)(((u16)scfg->f04 << 2) & 0x000C);
        n_reg->chctla &= 0xFF8F;
        n_reg->chctla |= (u16)(((u16)scfg->f05 << 4) & 0x0070);
        n_reg->chctla &= 0xFFFD;
        n_reg->chctla |= (u16)(((u16)scfg->f06 << 1) & 0x0002);
        n_reg->mpofn &= 0xFFF0;
        mpoff_ptr = &n_reg->mpofn;
        mpoff_shift = 0;
        mp1 = n_reg->mpabn0;
        map_pairs = 2;
        break;

    case 8: /* NBG1 */
        s_reg->bgon &= 0xFFFD;
        s_reg->bgon |= (u16)(((u16)scfg->f00 << 1) & 0x0002);
        n_reg->chctla &= 0xFEFF;
        n_reg->chctla |= (u16)(((u16)scfg->f01 << 8) & 0x0100);
        n_reg->pncn1 = scfg->f0a;
        n_reg->pncn1 &= 0x7FFF;
        n_reg->pncn1 |= (u16)(((u16)scfg->f02 << 15) & 0x8000);
        n_reg->pncn1 &= 0xBFFF;
        n_reg->pncn1 |= flip_bit;
        n_reg->plsz &= 0xFFF3;
        n_reg->plsz |= (u16)(((u16)scfg->f03 << 2) & 0x000C);
        n_reg->chctla &= 0xF3FF;
        n_reg->chctla |= (u16)(((u16)scfg->f04 << 10) & 0x0C00);
        n_reg->chctla &= 0xCFFF;
        n_reg->chctla |= (u16)(((u16)scfg->f05 << 12) & 0x3000);
        n_reg->chctla &= 0xFDFF;
        n_reg->chctla |= (u16)(((u16)scfg->f06 << 9) & 0x0200);
        n_reg->mpofn &= 0xFF0F;
        mpoff_ptr = &n_reg->mpofn;
        mpoff_shift = 4;
        mp1 = n_reg->mpabn1;
        map_pairs = 2;
        break;

    case 16: /* NBG2 */
        s_reg->bgon &= 0xFFFB;
        s_reg->bgon |= (u16)(((u16)scfg->f00 << 2) & 0x0004);
        n_reg->chctlb &= 0xFFFE;
        n_reg->chctlb |= (u16)(scfg->f01 & 1);
        n_reg->pncn2 = scfg->f0a;
        n_reg->pncn2 &= 0x7FFF;
        n_reg->pncn2 |= (u16)(((u16)scfg->f02 << 15) & 0x8000);
        n_reg->pncn2 &= 0xBFFF;
        n_reg->pncn2 |= flip_bit;
        n_reg->plsz &= 0xFFCF;
        n_reg->plsz |= (u16)(((u16)scfg->f03 << 4) & 0x0030);
        n_reg->chctlb &= 0xFFFD;
        n_reg->chctlb |= (u16)(((u16)scfg->f05 << 1) & 0x0002);
        n_reg->mpofn &= 0xF0FF;
        mpoff_ptr = &n_reg->mpofn;
        mpoff_shift = 8;
        mp1 = n_reg->mpabn2;
        map_pairs = 2;
        break;

    case 32: /* NBG3 */
        s_reg->bgon &= 0xFFF7;
        s_reg->bgon |= (u16)(((u16)scfg->f00 << 3) & 0x0008);
        n_reg->chctlb &= 0xFFEF;
        n_reg->chctlb |= (u16)(((u16)scfg->f01 << 4) & 0x0010);
        n_reg->pncn3 = scfg->f0a;
        n_reg->pncn3 &= 0x7FFF;
        n_reg->pncn3 |= (u16)(((u16)scfg->f02 << 15) & 0x8000);
        n_reg->pncn3 &= 0xBFFF;
        n_reg->pncn3 |= flip_bit;
        n_reg->plsz &= 0xFF3F;
        n_reg->plsz |= (u16)(((u16)scfg->f03 << 6) & 0x00C0);
        n_reg->chctlb &= 0xFFDF;
        n_reg->chctlb |= (u16)(((u16)scfg->f05 << 5) & 0x0020);
        n_reg->mpofn &= 0x0FFF;
        mpoff_ptr = &n_reg->mpofn;
        mpoff_shift = 12;
        mp1 = n_reg->mpabn3;
        map_pairs = 2;
        break;

    case 1: /* RBG0 */
        s_reg->bgon &= 0xFFEF;
        s_reg->bgon |= (u16)(((u16)scfg->f00 << 4) & 0x0010);
        n_reg->chctlb &= 0xFEFF;
        n_reg->chctlb |= (u16)(((u16)scfg->f01 << 8) & 0x0100);
        n_reg->pncr = scfg->f0a;
        n_reg->pncr &= 0x7FFF;
        n_reg->pncr |= (u16)(((u16)scfg->f02 << 15) & 0x8000);
        n_reg->pncr &= 0xBFFF;
        n_reg->pncr |= flip_bit;
        n_reg->chctlb &= 0xFBFF;
        n_reg->chctlb |= (u16)(((u16)scfg->f04 << 10) & 0x0400);
        n_reg->chctlb &= 0x8FFF;
        n_reg->chctlb |= (u16)(((u16)scfg->f05 << 12) & 0x7000);
        n_reg->chctlb &= 0xFDFF;
        n_reg->chctlb |= (u16)(((u16)scfg->f06 << 9) & 0x0200);
        map_pairs = 8;

        if (G_SCL_RA == 1 && G_SCL_RB == 1) {
            n_reg->mpofr &= 0xFFF0;
            mpoff_ptr = &n_reg->mpofr;
            mpoff_shift = 0;
            mp1 = n_reg->mpabra;
            mp2 = n_reg->mpabrb;

            tmp = (u16)((((u16)scfg->f03 << 8) & 0x0300) | (((u16)scfg->f03 << 12) & 0x3000));
            n_reg->plsz &= 0xFCFF;
            n_reg->plsz |= tmp;

            tmp = (u16)((((u16)scfg->f07 << 10) & 0x0C00) | (((u16)scfg->f07 << 14) & 0xC000));
            n_reg->plsz &= 0x33FF;
            n_reg->plsz |= tmp;
        } else if (G_SCL_RA == 1) {
            n_reg->mpofr &= 0xFFF0;
            mpoff_ptr = &n_reg->mpofr;
            mpoff_shift = 0;
            mp1 = n_reg->mpabra;

            n_reg->plsz &= 0xFCFF;
            n_reg->plsz |= (u16)(((u16)scfg->f03 << 8) & 0x0300);
            n_reg->plsz &= 0xF3FF;
            n_reg->plsz |= (u16)(((u16)scfg->f07 << 10) & 0x0C00);
        } else if (G_SCL_RB == 1) {
            n_reg->mpofr &= 0xFF0F;
            mpoff_ptr = &n_reg->mpofr;
            mpoff_shift = 4;
            mp1 = n_reg->mpabrb;

            n_reg->plsz &= 0xCFFF;
            n_reg->plsz |= (u16)(((u16)scfg->f03 << 12) & 0x3000);
            n_reg->plsz &= 0x3FFF;
            n_reg->plsz |= (u16)(((u16)scfg->f07 << 14) & 0xC000);
        }
        break;

    case 2: /* RBG1 */
        if (G_SCL_RA == 1 && G_SCL_RB == 2) {
            s_reg->bgon &= 0xFFDF;
            if (scfg->f00 != 0) {
                s_reg->bgon |= 0x0020;
            }
            n_reg->chctla &= 0xFFFE;
            n_reg->chctla |= (u16)(scfg->f01 & 1);
            n_reg->pncn0 = scfg->f0a;
            n_reg->pncn0 &= 0x7FFF;
            n_reg->pncn0 |= (u16)(((u16)scfg->f02 << 15) & 0x8000);
            n_reg->pncn0 &= 0xBFFF;
            n_reg->pncn0 |= flip_bit;
            n_reg->plsz &= 0xCFFF;
            n_reg->plsz |= (u16)(((u16)scfg->f03 << 12) & 0x3000);
            n_reg->plsz &= 0x3FFF;
            n_reg->plsz |= (u16)(((u16)scfg->f07 << 14) & 0xC000);
            n_reg->chctla &= 0xFF8F;
            n_reg->chctla |= (u16)(((u16)scfg->f05 << 4) & 0x0070);
            n_reg->chctla &= 0xFFFD;
            map_pairs = 8;
            n_reg->mpofr &= 0xFF0F;
            mpoff_ptr = &n_reg->mpofr;
            mpoff_shift = 4;
            mp1 = n_reg->mpabrb;
        }
        break;

    default:
        break;
    }

    plate_addr = scfg->plate_addr;
    if (scfg->f06 == 1) {
        unit = (u16)(((plate_addr[0] - VDP2_VRAM_BASE) >> 17) & 7);
        *mpoff_ptr |= (u16)(unit << mpoff_shift);
    } else {
        if (scfg->f02 == 1) {
            unit = (u16)((scfg->f01 == 0) ? 0x2000 : 0x0800);
        } else {
            unit = (u16)((scfg->f01 == 0) ? 0x4000 : 0x1000);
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
