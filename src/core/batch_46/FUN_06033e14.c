/* ROM 0x06033E14 */
// @func 0x06033E14 DECOMPILED
#include "sh2.h"

extern void FUN_060afb14(s32 a);
extern void FUN_060b0514(s32 a, s32 b, s32 c, s32 d, s32 spr_id, s16 *pos, s32 g);
extern void FUN_06007ac8(s32 a, s32 b, void *src);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);

#define G_06074430 (*(volatile u16 *)0x06074430)
#define G_06074439 (*(volatile s8 *)0x06074439)
#define G_0607443A (*(volatile s8 *)0x0607443A)
#define G_0607AF8C (*(volatile u8 *)0x0607AF8C)
#define G_060A49C6 (*(volatile s8 *)0x060A49C6)
#define G_060A49C7 (*(volatile s8 *)0x060A49C7)
#define G_060A49C8 (*(volatile u8 *)0x060A49C8)
#define G_060A49CC (*(volatile s16 *)0x060A49CC)
#define G_060A6CE8 ((volatile u32 *)0x060A6CE8)
#define G_060A8BD0 ((const u32 *)0x060A8BD0)
#define G_060A8BD8 ((const u8 *)0x060A8BD8)

void FUN_06033e14(u32 arg0)
{
    u8 pal_buf[512];
    s16 y_tbl[4];
    s16 pos[2];
    u32 *y_dst;
    s32 i;
    u8 idx;

    y_dst = (u32 *)y_tbl;
    y_dst[0] = G_060A8BD0[0];
    y_dst[1] = G_060A8BD0[1];

    for (i = 0; i < 512; i++) {
        pal_buf[i] = G_060A8BD8[i];
    }

    G_06074430 = 0x057B;

    idx = G_0607AF8C;
    G_0607AF8C = (u8)(idx + 1);
    G_060A6CE8[idx] = 0x0002057B;

    idx = G_0607AF8C;
    G_0607AF8C = (u8)(idx + 1);
    G_060A6CE8[idx] = 0x0002057C;

    FUN_060afb14(0);

    pos[0] = 0;
    pos[1] = 0;
    FUN_060b0514(0x03BF, 0, 0x00A0, 0xFFFF, 0, pos, 0xFFFF);

    pos[0] = 72;
    pos[1] = 40;
    FUN_060b0514(0x03BF, 0, 0x00A0, 0xFFFF, 13, pos, 0xFFFF);

    if (G_060A49C8 == 0) {
        if (G_060A49C7 > 0) {
            pos[0] = 120;
            pos[1] = 84;
            FUN_060b0514(0x03BF, 0, 0x00A0, 0xFFFF, 9, pos, 0xFFFF);
        }

        pos[0] = 120;
        pos[1] = 116;
        FUN_060b0514(0x03BF, 0, 0x00A0, 0xFFFF, 10, pos, 0xFFFF);

        if (G_060A49C6 > 0) {
            pos[1] = 148;
            FUN_060b0514(0x03BF, 0, 0x00A0, 0xFFFF, 11, pos, 0xFFFF);
            pos[1] = 180;
            FUN_060b0514(0x03BF, 0, 0x00A0, 0xFFFF, 12, pos, 0xFFFF);
        }

        if ((arg0 & 3) == 0) {
            G_06074439 = (s8)(G_06074439 + 1);
            if (G_06074439 > 7) {
                G_06074439 = 0;
            }
        }

        pos[0] = 92;
        pos[1] = y_tbl[G_060A49CC];
        FUN_060b0514(0x03BF, 0, 0x00A0, 0xFFFF, (s32)G_06074439 + 1, pos, 0xFFFF);

        if ((arg0 & 3) == 0) {
            FUN_06007ac8(0x01C0, 16, pal_buf + ((s32)G_0607443A << 5));
            G_0607443A = (s8)(G_0607443A + 1);
            if (G_0607443A > 15) {
                G_0607443A = 0;
            }
        }
    }

    FUN_060afbd8();
    FUN_060aeb48();

    G_06074430 = 0x05AF;

    idx = G_0607AF8C;
    G_0607AF8C = (u8)(idx + 1);
    G_060A6CE8[idx] = 0x000205AF;
}
