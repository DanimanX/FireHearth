/* Translation unit tu_0603b918 (0x0603B918..0x0603BB84, 620 bytes) */
#include "sh2.h"

extern void FUN_0603bdbc(s32 x, s32 y, s32 shape);
extern void FUN_0603c60c(s16 prev_row, s16 cur_row);
extern void FUN_0603d6d8(s32 x, s32 y, s32 code);

/* @func 0x0603B918 DECOMPILED */
void FUN_0603b918(s16 slot)
{
    s16 *px = (s16 *)0x060A4D4E;
    s16 *py = (s16 *)0x060A4D50;
    u16 *cnt = (u16 *)0x0607442E;

    FUN_0603bdbc(*px + 16, slot * 16 + *py + 20, 26);

    if (*cnt < 93) {
        if (((s8 *)0x060A4A02)[*cnt] != -1) {
            FUN_0603bdbc(*px + 0x110, *py + 112, 75);
        }
    }

    if (*cnt > 0) {
        FUN_0603bdbc(*px + 0x110, *py, 76);
    }
}

/* @func 0x0603B98C DECOMPILED */
void FUN_0603b98c(u16 cmd)
{
    s16 *cur_row;
    u16 *scroll_top;
    s16 row;
    s32 top;

    cur_row = (s16 *)0x060A4D00;
    scroll_top = (u16 *)0x0607442E;
    row = *cur_row;
    top = (s32)(*scroll_top);

    if (cmd == 1) {
        if (row > 0) {
            *cur_row = (s16)(*cur_row - 1);
            FUN_0603c60c((s16)(*cur_row + 1), *cur_row);
            return;
        }
        if (top > 0) {
            *scroll_top = (u16)(*scroll_top - 1);
            FUN_0603c60c((s16)(*cur_row + 1), *cur_row);
        }
        return;
    }

    if (cmd == 2) {
        if (row < 5 && ((s8 *)0x060A49FC)[top + row] != -1) {
            *cur_row = (s16)(*cur_row + 1);
            FUN_0603c60c((s16)(*cur_row - 1), *cur_row);
            return;
        }
        if (((s8 *)0x060A49FC)[top + row] == -1 || top >= 93) {
            return;
        }
        *scroll_top = (u16)(*scroll_top + 1);
        FUN_0603c60c((s16)(*cur_row - 1), *cur_row);
        return;
    }

    if (cmd == 5) {
        *cur_row = 0;
        *scroll_top = 0;
        FUN_0603c60c(1, 0);
        return;
    }

    if (cmd == 6) {
        *scroll_top = 0;
        while ((s32)(*scroll_top) < 93 &&
               ((s8 *)0x060A4A02)[*scroll_top] != -1) {
            *scroll_top = (u16)(*scroll_top + 1);
        }
        *cur_row = 0;
        while (*cur_row < 5 &&
               ((s8 *)0x060A49FD)[(u32)(*scroll_top) + (s32)(*cur_row)] != -1) {
            *cur_row = (s16)(*cur_row + 1);
        }
        FUN_0603c60c((s16)(*cur_row + 1), *cur_row);
    }
}

typedef union {
    u32 align;
    struct {
        s16 x;
        s16 y;
    } rec[6];
} tbl_060a93e4_t;

/* @func 0x0603BAB2 DECOMPILED */
void FUN_0603bab2(u16 index)
{
    tbl_060a93e4_t t;

    t = *(const tbl_060a93e4_t *)0x060A93E4;
    FUN_0603bdbc(t.rec[index].x, t.rec[index].y, 26);
    FUN_0603d6d8(t.rec[index].x, t.rec[index].y, (index == 5) ? 136 : 40);
}
