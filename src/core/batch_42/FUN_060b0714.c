/* ROM 0x060B0714 */
// @func 0x060B0714 DECOMPILED
#include "sh2.h"

extern void FUN_06042e00(u32 a0, u32 a1, u32 a2);
extern void FUN_06042e04(void);
extern void FUN_060b769c(s32 prio);
extern void FUN_060a9b60(u32 dst, u32 src, u32 len);
extern void FUN_060a9c90(void);

/* Appends a VDP1 scaled sprite command (SPR_2ScaleSpr) to the command buffer,
 * flushing via DMA every 80 entries and validating character/Gouraud indices. */
void FUN_060b0714(s32 draw_prio, u16 dir, u16 draw_mode, u16 color,
                  u16 char_no, s16 *xy, u16 gour_no)
{
    u32 char_off;
    u32 tbl;
    u32 cmd;
    u16 dm;

    if (*(s32 *)0x060C3BEC >= (s32)*(u16 *)0x060C3C1C) {
        FUN_06042e00(0x060C58B4, 0x060C5894, 0x060C581C);
        FUN_06042e04();
    }

    if ((s32)(u32)char_no >= *(s32 *)0x060C3BE4) {
        FUN_06042e00(0x060C58B4, 0x060C5894, 0x060C577C);
        FUN_06042e04();
    }

    char_off = (u32)char_no * 10;
    tbl = *(u32 *)0x060C3BE0 + char_off;
    if (*(u16 *)(tbl + 0) == 0) {
        FUN_06042e00(0x060C58B4, 0x060C5894, 0x060C5884);
        FUN_06042e04();
    }

    if (gour_no != 0xFFFF && (s32)(u32)gour_no >= (s32)*(u16 *)0x060C3C20) {
        FUN_06042e00(0x060C58B4, 0x060C5894, 0x060C5730);
        FUN_06042e04();
    }

    if (*(u32 *)0x060C3BF4 != 0) {
        FUN_060b769c(draw_prio);
    }

    if (*(s32 *)0x060C4668 >= 80) {
        FUN_060a9b60(*(u32 *)0x060C3C08 + (*(u32 *)0x060C466C << 5),
                     0x060C3C66, 0x0A00);
        FUN_060a9c90();
        *(u32 *)0x060C466C += 80;
        *(s32 *)0x060C4668 = 0;
        *(u32 *)0x060C4670 = 0x060C3C66;
    }

    cmd = *(u32 *)0x060C4670;
    *(u32 *)0x060C4670 = cmd + 32;
    *(s32 *)0x060C4668 += 1;
    *(s32 *)0x060C3BEC += 1;

    *(u16 *)(cmd + 0) = (u16)(dir | 1);
    tbl = *(u32 *)0x060C3BE0 + char_off;
    *(u16 *)(cmd + 8) = *(u16 *)(tbl + 0);
    *(u16 *)(cmd + 10) = *(u16 *)(tbl + 2);

    dm = (u16)((draw_mode & 0xFFC7) | *(u16 *)(tbl + 4));
    *(u16 *)(cmd + 4) = dm;

    if (color == 0xFFFF) {
        color = *(u16 *)(tbl + 6);
    }
    if ((dm & 0x38) == 8) {
        *(u16 *)(cmd + 6) = (u16)((color << 2) + *(u16 *)0x060C3C2C);
    } else {
        *(u16 *)(cmd + 6) = color;
    }

    if ((dir & 0x0F00) != 0) {
        *(s16 *)(cmd + 12) = xy[0];
        *(s16 *)(cmd + 14) = xy[1];
        *(s16 *)(cmd + 16) = xy[2];
        *(s16 *)(cmd + 18) = xy[3];
    } else {
        *(s16 *)(cmd + 12) = xy[0];
        *(s16 *)(cmd + 14) = xy[1];
        *(s16 *)(cmd + 20) = xy[2];
        *(s16 *)(cmd + 22) = xy[3];
    }

    if (gour_no == 0xFFFF) {
        *(u16 *)(cmd + 28) = 0;
    } else {
        *(u16 *)(cmd + 28) = (u16)(*(u16 *)0x060C3C64 + gour_no);
    }
}
