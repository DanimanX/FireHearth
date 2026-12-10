/* ROM 0x06029516 */
// @func 0x06029516 DECOMPILED
#include "sh2.h"

#define G_0609C1E2 (*(volatile s16 *)0x0609C1E2u)
#define G_060A14CC (*(volatile s32 *)0x060A14CCu)
#define G_060A16B4 (*(volatile u8  *)0x060A16B4u)
#define G_060A47F0 (*(volatile s16 *)0x060A47F0u)
#define G_060BFBCC (*(volatile s16 *)0x060BFBCCu)

extern void FUN_060ac318(s32 layer);
extern void FUN_060ac32c(void);
extern void FUN_060ac348(s32 x, s32 y, s32 z);

/* Per-frame scene update: snapshots state, dispatches stage callback, and applies VDP2 scroll. */
void FUN_06029516(void)
{
    volatile u16 *src16;
    volatile u16 *dst16;
    volatile s32 *base_pos;
    volatile s32 *off_pos;
    volatile s32 *cur_cam;
    volatile s32 *prev_cam;
    volatile s32 *delta_cam;
    void (*handler)(void);
    s32 i;
    s16 off;

    src16 = (volatile u16 *)0x060BFBCCu;
    dst16 = (volatile u16 *)0x060A47DAu;
    for (i = 0; i < 9; i++) {
        dst16[i] = src16[i];
    }

    if (G_060A47F0 == 2) {
        G_060A47F0 = 0;
    }

    if (G_0609C1E2 > 0) {
        G_0609C1E2 = (s16)(G_0609C1E2 - 1);
        return;
    }

    G_060A14CC++;

    off = (s16)(G_060BFBCC * 52);
    handler = (void (*)(void))(*(volatile u32 *)(0x06068B28u + off));
    handler();

    base_pos = (volatile s32 *)0x060A14ACu;
    off_pos  = (volatile s32 *)0x060A47B0u;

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

    cur_cam   = (volatile s32 *)0x060A1458u;
    prev_cam  = (volatile s32 *)0x060A147Cu;
    delta_cam = (volatile s32 *)0x060A16ACu;

    delta_cam[0] = cur_cam[0] - prev_cam[0];
    delta_cam[1] = cur_cam[1] - prev_cam[1];

    for (i = 0; i < 9; i++) {
        prev_cam[i] = cur_cam[i];
    }

    cur_cam[2] = 0;
    cur_cam[3] = 0;
}
