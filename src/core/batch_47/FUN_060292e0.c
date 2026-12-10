/* ROM 0x060292E0 */
// @func 0x060292E0 DECOMPILED
#include "sh2.h"

#define G_0609C1E4 (*(volatile s16 *)0x0609C1E4u)
#define G_0609CCD0 (*(volatile s16 *)0x0609CCD0u)
#define G_0609CCE0 (*(volatile s16 *)0x0609CCE0u)
#define G_060A1478 (*(volatile s16 *)0x060A1478u)
#define G_060A16E0 (*(volatile s8  *)0x060A16E0u)
#define G_060A4814 (*(volatile u8  *)0x060A4814u)
#define G_060BFBCC (*(volatile s16 *)0x060BFBCCu)
#define G_060C54D8 (*(volatile s16 *)0x060C54D8u)

extern void FUN_0602a024(s32 a0, s32 a1);
extern void FUN_0602a06e(s32 a0, s32 a1);
extern void FUN_0602a14c(s32 a0, s32 a1);
extern void FUN_0602a1ca(s32 a0, s32 a1);

/* Saves or restores VDP2 layer/color-offset/priority state according to mode. */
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
