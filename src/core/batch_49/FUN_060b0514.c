/* ROM 0x060B0514 */
// @func 0x060B0514 DECOMPILED
#include "sh2.h"

extern void FUN_06042e00(void *a, void *b, void *c);
extern void FUN_06042e04(void);
extern void FUN_060b769c(s32 prio);
extern void FUN_060a9b60(u32 dst, u32 src, u32 size);
extern void FUN_060a9c90(void);

void FUN_060b0514(s32 prio, u16 dir, u16 draw_mode, u16 color,
                  u16 char_no, const s16 *xy, u16 gour_tbl_no)
{
    u32 offset;
    u8 *char_entry;
    u16 *cmd;
    u16 final_mode;

    if (*(s32 *)0x060C3BEC >= (s32)*(u16 *)0x060C3C1C) {
        FUN_06042e00((void *)0x060C58B4, (void *)0x060C5878, (void *)0x060C581C);
        FUN_06042e04();
    }

    if ((s32)(u32)char_no >= *(s32 *)0x060C3BE4) {
        FUN_06042e00((void *)0x060C58B4, (void *)0x060C5878, (void *)0x060C577C);
        FUN_06042e04();
    }

    offset = (u32)char_no * 10U;
    char_entry = (u8 *)(*(u32 *)0x060C3BE0 + offset);
    if (*(u16 *)char_entry == 0) {
        FUN_06042e00((void *)0x060C58B4, (void *)0x060C5878, (void *)0x060C5884);
        FUN_06042e04();
    }

    if (gour_tbl_no != 0xFFFFU && (s32)(u32)gour_tbl_no >= (s32)*(u16 *)0x060C3C20) {
        FUN_06042e00((void *)0x060C58B4, (void *)0x060C5878, (void *)0x060C5730);
        FUN_06042e04();
    }

    if (*(u32 *)0x060C3BF4 != 0) {
        FUN_060b769c(prio);
    }

    if (*(s32 *)0x060C4668 >= 80) {
        FUN_060a9b60(*(u32 *)0x060C3C08 + (*(u32 *)0x060C466C << 5),
                     0x060C3C66U, 0x0A00U);
        FUN_060a9c90();
        *(u32 *)0x060C466C += 80U;
        *(u32 *)0x060C4668 = 0;
        *(u32 *)0x060C4670 = 0x060C3C66U;
    }

    cmd = (u16 *)(*(u32 *)0x060C4670);
    *(u32 *)0x060C4670 += 32U;
    *(u32 *)0x060C4668 += 1U;
    *(u32 *)0x060C3BEC += 1U;

    char_entry = (u8 *)(*(u32 *)0x060C3BE0 + offset);
    cmd[0] = dir;
    cmd[4] = *(u16 *)(char_entry + 0);
    cmd[5] = *(u16 *)(char_entry + 2);

    final_mode = (u16)((draw_mode & 0xFFC7U) | *(u16 *)(char_entry + 4));
    cmd[2] = final_mode;

    if (color == 0xFFFFU) {
        color = *(u16 *)(char_entry + 6);
    }

    if ((final_mode & 0x0038U) == 0x0008U) {
        cmd[3] = (u16)((color << 2) + *(u16 *)0x060C3C2C);
    } else {
        cmd[3] = color;
    }

    cmd[6] = (u16)xy[0];
    cmd[7] = (u16)xy[1];

    if (gour_tbl_no == 0xFFFFU) {
        cmd[14] = 0;
    } else {
        cmd[14] = (u16)(*(u16 *)0x060C3C64 + gour_tbl_no);
    }
}
