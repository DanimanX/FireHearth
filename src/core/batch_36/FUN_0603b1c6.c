/* ROM 0x0603B1C6 */
// @func 0x0603B1C6 DECOMPILED
#include "sh2.h"

/* Dispatches menu/UI cursor rendering based on the state word at 0x060A4CF4.
 * State 6 invokes the local helper (0x0603B258) with 0x060A4CFA; states 13,
 * 16, 19, 22, and 25 tail-call FUN_0603b850, FUN_0603b918, FUN_0603b772,
 * FUN_0603bab2, and FUN_0603bb84 respectively. */
extern void FUN_0603bdbc(s16 x, s16 y, s16 frame);
extern void FUN_0603b850(s16 arg);
extern void FUN_0603b918(s16 arg);
extern void FUN_0603b772(s16 arg);
extern void FUN_0603bab2(s16 arg);
extern void FUN_0603bb84(s16 arg);

#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4)
#define G_060A4CFA (*(volatile s16 *)0x060A4CFA)
#define G_060A4CFC (*(volatile s16 *)0x060A4CFC)
#define G_060A4CFE (*(volatile s16 *)0x060A4CFE)
#define G_060A4D00 (*(volatile s16 *)0x060A4D00)
#define G_060A4D02 (*(volatile s16 *)0x060A4D02)
#define G_060A4D04 (*(volatile s16 *)0x060A4D04)
#define G_060A4D0A (*(volatile u8 *)0x060A4D0A)
#define G_0607488E (*(volatile u16 *)0x0607488E)

static void helper_0603b258(s16 idx)
{
    u32 pos_buf[13];
    u32 frame_buf[2];
    const u32 *src_pos;
    const u32 *src_frame;
    s16 *pos_xy;
    s16 *frames;
    s32 i;
    u16 anim;

    src_pos = (const u32 *)0x060A9260;
    for (i = 0; i < 13; i++) {
        pos_buf[i] = src_pos[i];
    }

    src_frame = (const u32 *)0x060A9294;
    frame_buf[0] = src_frame[0];
    frame_buf[1] = src_frame[1];

    if ((G_060A4D0A & 7U) == 0) {
        G_0607488E = (u16)(G_0607488E + 1);
        if (G_0607488E > 3U) {
            G_0607488E = 0;
        }
    }

    anim = G_0607488E;
    frames = (s16 *)frame_buf;
    pos_xy = (s16 *)pos_buf + (u32)(u16)idx * 2;
    FUN_0603bdbc(pos_xy[0], pos_xy[1], frames[anim]);
}

void FUN_0603b1c6(void)
{
    switch (G_060A4CF4) {
    case 6:
        helper_0603b258(G_060A4CFA);
        break;
    case 13:
        FUN_0603b850(G_060A4CFE);
        break;
    case 16:
        FUN_0603b918(G_060A4D00);
        break;
    case 19:
        FUN_0603b772(G_060A4CFC);
        break;
    case 22:
        FUN_0603bab2(G_060A4D02);
        break;
    case 25:
        FUN_0603bb84(G_060A4D04);
        break;
    default:
        break;
    }
}
