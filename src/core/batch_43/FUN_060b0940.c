/* ROM 0x060B0940 */
// @func 0x060B0940 DECOMPILED
#include "sh2.h"

extern void FUN_06042e00(const void *a, const void *b, const void *c);
extern void FUN_06042e04(void);
extern void FUN_060b769c(s32 z_val);
extern void FUN_060a9b60(void *dst, const void *src, s32 len);
extern void FUN_060a9c90(void);
extern void FUN_06055f78(void *dst, const void *src, s32 len);

void FUN_060b0940(s32 z_val, u16 dir, u16 draw_mode, u16 color,
                  u16 char_no, const void *xy, u16 gouraud_no)
{
    u8 *char_tbl;
    u32 char_off;
    u8 *cmd;
    u16 mode;
    u16 col;

    if (*(s32 *)0x060C3BEC >= (s32)*(u16 *)0x060C3C1C) {
        FUN_06042e00((const void *)0x060C58B4, (const void *)0x060C58A0, (const void *)0x060C581C);
        FUN_06042e04();
    }

    if ((s32)char_no >= *(s32 *)0x060C3BE4) {
        FUN_06042e00((const void *)0x060C58B4, (const void *)0x060C58A0, (const void *)0x060C577C);
        FUN_06042e04();
    }

    char_tbl = *(u8 **)0x060C3BE0;
    char_off = (u32)char_no * 10U;
    if (*(u16 *)(char_tbl + char_off) == 0) {
        FUN_06042e00((const void *)0x060C58B4, (const void *)0x060C58A0, (const void *)0x060C5884);
        FUN_06042e04();
    }

    if (gouraud_no != 0xFFFFU && (s32)gouraud_no >= (s32)*(u16 *)0x060C3C20) {
        FUN_06042e00((const void *)0x060C58B4, (const void *)0x060C58A0, (const void *)0x060C5730);
        FUN_06042e04();
    }

    if (*(s32 *)0x060C3BF4 != 0) {
        FUN_060b769c(z_val);
    }

    if (*(s32 *)0x060C4668 >= 80) {
        FUN_060a9b60((void *)(*(u32 *)0x060C3C08 + (*(u32 *)0x060C466C << 5)),
                     (const void *)0x060C3C66, 0x0A00);
        FUN_060a9c90();
        *(s32 *)0x060C466C += 80;
        *(s32 *)0x060C4668 = 0;
        *(u32 *)0x060C4670 = 0x060C3C66U;
    }

    cmd = *(u8 **)0x060C4670;
    *(u8 **)0x060C4670 = cmd + 32;
    *(s32 *)0x060C4668 += 1;
    *(s32 *)0x060C3BEC += 1;

    *(u16 *)(cmd + 0) = (u16)(dir | 2U);
    char_tbl = *(u8 **)0x060C3BE0;
    *(u16 *)(cmd + 8) = *(u16 *)(char_tbl + char_off);
    *(u16 *)(cmd + 10) = *(u16 *)(char_tbl + char_off + 2);

    mode = (u16)((draw_mode & 0xFFC7U) | *(u16 *)(char_tbl + char_off + 4));
    *(u16 *)(cmd + 4) = mode;

    col = color;
    if (col == 0xFFFFU) {
        col = *(u16 *)(char_tbl + char_off + 6);
    }
    if ((mode & 0x38U) == 8U) {
        *(u16 *)(cmd + 6) = (u16)((col << 2) + *(u16 *)0x060C3C2C);
    } else {
        *(u16 *)(cmd + 6) = col;
    }

    FUN_06055f78(cmd + 12, xy, 16);

    if (gouraud_no == 0xFFFFU) {
        *(u16 *)(cmd + 28) = 0;
    } else {
        *(u16 *)(cmd + 28) = (u16)(*(u16 *)0x060C3C64 + gouraud_no);
    }
}
