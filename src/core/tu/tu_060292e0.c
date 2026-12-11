/* Translation unit tu_060292e0 (0x060292E0..0x060296E4, 1028 bytes) */
#include "sh2.h"

extern void FUN_0602a024(s32 a0, s32 a1);
extern void FUN_0602a06e(s32 a0, s32 a1);
extern void FUN_0602a14c(s32 a0, s32 a1);
extern void FUN_0602a1ca(s32 a0, s32 a1);
extern void FUN_060198d4(void);
extern void FUN_060ac318(s32 layer);
extern void FUN_060ac32c(void);
extern void FUN_060ac348(s32 x, s32 y, s32 z);

#define G_0609C1E2 (*(volatile s16 *)0x0609C1E2u)
#define G_0609C1E4 (*(volatile s16 *)0x0609C1E4u)
#define G_0609CCD0 (*(volatile s16 *)0x0609CCD0u)
#define G_0609CCD2 (*(vu8 *)0x0609CCD2u)
#define G_0609CCE0 (*(volatile s16 *)0x0609CCE0u)
#define G_060A1458 ((s32 *)0x060A1458u)
#define G_060A1478 (*(volatile s16 *)0x060A1478u)
#define G_060A147C ((vu32 *)0x060A147Cu)
#define G_060A14AC 0x060A14ACu
#define G_060A14CC (*(volatile s32 *)0x060A14CCu)
#define G_060A16B4 (*(volatile u8 *)0x060A16B4u)
#define G_060A16E0 (*(volatile s8 *)0x060A16E0u)
#define G_060A47F0 (*(volatile s16 *)0x060A47F0u)
#define G_060A4814 (*(volatile u8 *)0x060A4814u)
#define G_060BFBCC (*(volatile s16 *)0x060BFBCCu)
#define G_060C54D8 (*(volatile s16 *)0x060C54D8u)

/* @func 0x060292E0 DECOMPILED */
void FUN_060292e0(s16 mode)
{
    volatile u8 *dst_prio;
    volatile u8 *src_prio;
    volatile u8 *saved_b;
    s8 idx;

    dst_prio = (volatile u8 *)0x0609CCE2u;
    saved_b  = (volatile u8 *)0x0609CCD3u;

    switch (mode) {
    case 0:
        break;
    case 1:
        src_prio = (volatile u8 *)0x060A16D8u;
        dst_prio[0] = src_prio[0];
        dst_prio[1] = src_prio[1];
        dst_prio[2] = src_prio[2];
        dst_prio[3] = src_prio[3];

        saved_b[1] = *(volatile u8 *)0x060A16CDu;
        FUN_0602a14c(1, 2);

        *(volatile u16 *)(0x060A1750u + (s32)G_060A1478 * 8) |= 0x0200u;

        if (G_060A16E0 != -1) {
            idx = G_060A16E0;
            *(volatile s8 *)(0x0609CCDBu + idx) = *(volatile s8 *)(0x060A16D4u + idx);
            FUN_0602a06e(G_060A16E0, 31);

            idx = G_060A16E0;
            *(volatile s8 *)(0x0609CCD7u + idx) = *(volatile s8 *)(0x060A16D0u + idx);
            FUN_0602a1ca(G_060A16E0, 0);

            idx = G_060A16E0;
            *(volatile s8 *)(0x0609CCD3u + idx) = *(volatile s8 *)(0x060A16CCu + idx);
            FUN_0602a14c(G_060A16E0, 2);

            *(volatile u16 *)(0x060A174Eu + (s32)G_060A1478 * 8 + (s32)G_060A16E0 * 2) |= 0x0200u;
        }

        FUN_0602a024(64 | (s32)G_060A16E0, 6);

        *(volatile s16 *)(0x060C262Cu + 36) = 0;
        if (G_060BFBCC == 35) {
            *(volatile u16 *)(0x060C262Cu + 38) = 0xC0C0u;
        } else {
            *(volatile u16 *)(0x060C262Cu + 38) = 0xF0F0u;
        }

        G_0609CCD0 = 1;
        G_0609CCE0 = 31;
        G_0609C1E4 = 0;
        if (G_060C54D8 == 0) {
            G_060C54D8 = 1;
        }
        break;
    case 2:
        G_0609CCD0 = 0;
        G_060A4814 = 0u;
        G_0609C1E4 = 0;
        FUN_0602a14c(1, saved_b[1]);

        if (G_060A16E0 != -1) {
            FUN_0602a06e(G_060A16E0, *(volatile s8 *)(0x0609CCDBu + G_060A16E0));
            FUN_0602a1ca(G_060A16E0, *(volatile u8 *)(0x0609CCD7u + G_060A16E0));
            FUN_0602a14c(G_060A16E0, saved_b[G_060A16E0]);
        }

        FUN_0602a024(0, (s8)dst_prio[0]);
        FUN_0602a024(1, (s8)dst_prio[1]);
        FUN_0602a024(2, (s8)dst_prio[2]);
        FUN_0602a024(3, (s8)dst_prio[3]);

        if (G_060C54D8 == 0) {
            G_060C54D8 = 1;
        }
        break;
    default:
        break;
    }
}

/* @func 0x060294AA DECOMPILED */
void FUN_060294aa(void)
{
    s32 *g = G_060A1458;
    s32 r4;
    s32 r5;
    s32 r6;
    s32 r3;

    if (G_0609CCD2 != 0) {
        G_0609CCD2 = 0;
        g[1] = 0;
        g[0] = 0;
    }
    FUN_060198d4();
    r4 = g[0] + g[2];
    r5 = g[6];
    if (!(r4 > g[4])) {
        r4 = g[4];
    }
    if (r4 >= r5) {
        r4 = r5;
    }
    r3 = g[3];
    r5 = g[1];
    r6 = g[5];
    r5 = r5 + r3;
    if (!(r5 > r6)) {
        r5 = r6;
    }
    r6 = g[7];
    if (r5 >= r6) {
        r5 = r6;
    }
    g[0] = r4;
    g[1] = r5;

    *(vu32 *)(G_060A14AC + 8) = G_060A147C[0];
    *(vu32 *)(G_060A14AC + 12) = G_060A147C[1];
    *(vu32 *)G_060A14AC = G_060A147C[0];
    *(vu32 *)(G_060A14AC + 4) = G_060A147C[1];
}

/* @func 0x06029516 DECOMPILED */
void FUN_06029516(void)
{
    typedef struct { u16 w[9]; } copy18_t;
    typedef struct { s32 l[9]; } copy36_t;
    s32 *base_pos;
    s32 *off_pos;
    s32 *cur_cam;
    s32 *prev_cam;
    s32 *delta_cam;
    void (*handler)(void);
    s16 off;

    *(copy18_t *)0x060A47DAu = *(const copy18_t *)0x060BFBCCu;

    if (G_060A47F0 == 2) {
        G_060A47F0 = 0;
    }

    if (G_0609C1E2 > 0) {
        G_0609C1E2 = (s16)(G_0609C1E2 - 1);
        return;
    }

    G_060A14CC++;

    off = (s16)(G_060BFBCC * 52);
    handler = (void (*)(void))(*(u32 *)(0x06068B28u + off));
    handler();

    base_pos = (s32 *)0x060A14ACu;
    off_pos  = (s32 *)0x060A47B0u;

    if ((G_060A16B4 & 2u) == 0u) {
        FUN_060ac318(8);
        FUN_060ac348(base_pos[2] + off_pos[2], base_pos[3] + off_pos[3], 0);
        FUN_060ac32c();
    }

    if ((G_060A16B4 & 1u) == 0u) {
        FUN_060ac318(4);
        FUN_060ac348(base_pos[0] + off_pos[0], base_pos[1] + off_pos[1], 0);
        FUN_060ac32c();
    }

    if ((G_060A16B4 & 4u) == 0u) {
        FUN_060ac318(16);
        FUN_060ac348(base_pos[4] + off_pos[4], base_pos[5] + off_pos[5], 0);
        FUN_060ac32c();
    }

    if ((G_060A16B4 & 8u) == 0u) {
        FUN_060ac318(32);
        FUN_060ac348(base_pos[6] + off_pos[6], base_pos[7] + off_pos[7], 0);
        FUN_060ac32c();
    }

    cur_cam   = (s32 *)0x060A1458u;
    prev_cam  = (s32 *)0x060A147Cu;
    delta_cam = (s32 *)0x060A16ACu;

    delta_cam[0] = cur_cam[0] - prev_cam[0];
    delta_cam[1] = cur_cam[1] - prev_cam[1];

    *(copy36_t *)prev_cam = *(const copy36_t *)cur_cam;

    cur_cam[2] = 0;
    cur_cam[3] = 0;
}
