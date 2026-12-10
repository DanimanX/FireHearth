/* ROM 0x060B00B8 */
// @func 0x060B00B8 DECOMPILED
#include "sh2.h"

/* Submits a VDP1 line command (CMDCTRL = 6, Sega SBL SPR_2Line). Checks
 * command and gouraud table limits, flushes the 80-entry staging buffer at
 * 0x060C3C66 to VDP1 VRAM when full, populates the 32-byte command entry,
 * and sets the optional gouraud shading table offset. */
extern void FUN_06042e00(u32 a, u32 b, u32 c);
extern void FUN_06042e04(void);
extern void FUN_060b769c(s32 prty);
extern void FUN_060a9b60(void *dst, void *src, u32 size);
extern void FUN_060a9c90(void);

#define G_060C3BEC (*(volatile s32 *)0x060C3BEC)
#define G_060C3BF4 (*(volatile u32 *)0x060C3BF4)
#define G_060C3C08 (*(volatile u32 *)0x060C3C08)
#define G_060C3C1C (*(volatile u16 *)0x060C3C1C)
#define G_060C3C20 (*(volatile u16 *)0x060C3C20)
#define G_060C3C2C (*(volatile u16 *)0x060C3C2C)
#define G_060C3C64 (*(volatile u16 *)0x060C3C64)
#define G_060C4668 (*(volatile s32 *)0x060C4668)
#define G_060C466C (*(volatile u32 *)0x060C466C)
#define G_060C4670 (*(u8 * volatile *)0x060C4670)

void FUN_060b00b8(s32 draw_prty, u16 draw_mode, u16 color, s16 *xy,
                  u16 gouraud_idx)
{
    u8 *cmd;
    u16 col_val;

    if (G_060C3BEC >= (s32)(u32)G_060C3C1C) {
        FUN_06042e00(0x060C58B4U, 0x060C5858U, 0x060C581CU);
        FUN_06042e04();
    }

    if (gouraud_idx != 0xFFFFU && (s32)(u32)gouraud_idx >= (s32)(u32)G_060C3C20) {
        FUN_06042e00(0x060C58B4U, 0x060C5858U, 0x060C5730U);
        FUN_06042e04();
    }

    if (G_060C3BF4 != 0U) {
        FUN_060b769c(draw_prty);
    }

    if (G_060C4668 >= 80) {
        FUN_060a9b60((void *)(G_060C3C08 + (G_060C466C << 5)),
                     (void *)0x060C3C66, 0x0A00U);
        FUN_060a9c90();
        G_060C466C = G_060C466C + 80U;
        G_060C4668 = 0;
        G_060C4670 = (u8 *)0x060C3C66;
    }

    cmd = G_060C4670;
    G_060C4670 = cmd + 32;
    G_060C4668 = G_060C4668 + 1;
    G_060C3BEC = G_060C3BEC + 1;

    *(u16 *)(cmd + 0) = 6U;
    *(u16 *)(cmd + 4) = draw_mode;

    if ((draw_mode & 0x0038U) == 0x0008U) {
        col_val = (u16)((color << 2) + G_060C3C2C);
    } else {
        col_val = color;
    }
    *(u16 *)(cmd + 6) = col_val;

    *(s16 *)(cmd + 12) = xy[0];
    *(s16 *)(cmd + 14) = xy[1];
    *(s16 *)(cmd + 16) = xy[2];
    *(s16 *)(cmd + 18) = xy[3];

    if (gouraud_idx == 0xFFFFU) {
        *(u16 *)(cmd + 28) = 0U;
    } else {
        *(u16 *)(cmd + 28) = (u16)(G_060C3C64 + gouraud_idx);
    }
}
