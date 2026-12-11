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

typedef struct {
    u16 control;
    u16 link;
    u16 draw_mode;
    u16 color;
    u16 char_addr;
    u16 char_size;
    s16 ax;
    s16 ay;
    s16 bx;
    s16 by;
    s16 cx;
    s16 cy;
    s16 dx;
    s16 dy;
    u16 grsh_addr;
    u16 dummy;
} SpCmd32;

#define G_060C3BEC (*(volatile s32 *)0x060C3BEC)
#define G_060C3BF4 (*(volatile u32 *)0x060C3BF4)
#define G_060C3C08 (*(volatile u32 *)0x060C3C08)
#define G_060C3C1C (*(volatile u16 *)0x060C3C1C)
#define G_060C3C20 (*(volatile u16 *)0x060C3C20)
#define G_060C3C2C (*(volatile u16 *)0x060C3C2C)
#define G_060C3C64 (*(volatile u16 *)0x060C3C64)
#define G_060C4668 (*(volatile s32 *)0x060C4668)
#define G_060C466C (*(volatile u32 *)0x060C466C)
#define G_060C4670 (*(SpCmd32 * volatile *)0x060C4670)

void FUN_060b00b8(s32 draw_prty, u16 draw_mode, s16 color, s16 *xy,
                  u16 gouraud_idx)
{
    SpCmd32 *cmd;
    s16 *dst;

    if (G_060C3BEC >= (s32)G_060C3C1C) {
        FUN_06042e00(0x060C58B4U, 0x060C5858U, 0x060C581CU);
        FUN_06042e04();
    }

    if (gouraud_idx != 0xFFFF && (s32)gouraud_idx >= (s32)G_060C3C20) {
        FUN_06042e00(0x060C58B4U, 0x060C5858U, 0x060C5730U);
        FUN_06042e04();
    }

    if (G_060C3BF4 != 0) {
        FUN_060b769c(draw_prty);
    }

    if (G_060C4668 >= 80) {
        FUN_060a9b60((void *)(G_060C3C08 + (G_060C466C << 5)),
                     (void *)0x060C3C66, 0x0A00U);
        FUN_060a9c90();
        G_060C466C = G_060C466C + 80;
        G_060C4668 = 0;
        G_060C4670 = (SpCmd32 *)0x060C3C66;
    }

    cmd = G_060C4670++;
    G_060C4668 = G_060C4668 + 1;
    G_060C3BEC = G_060C3BEC + 1;

    cmd->control = 6;
    cmd->draw_mode = draw_mode;

    if ((draw_mode & 0x0038) == 0x0008) {
        cmd->color = (u16)((color << 2) + G_060C3C2C);
    } else {
        cmd->color = (u16)color;
    }

    dst = &cmd->ax;
    *dst++ = *xy++;
    *dst++ = *xy++;
    *dst++ = *xy++;
    *dst = *xy;

    if (gouraud_idx == 0xFFFF) {
        cmd->grsh_addr = 0;
    } else {
        cmd->grsh_addr = (u16)(G_060C3C64 + gouraud_idx);
    }
}
