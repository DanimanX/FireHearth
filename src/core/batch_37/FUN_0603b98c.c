/* ROM 0x0603B98C */
// @func 0x0603B98C DECOMPILED
#include "sh2.h"

extern void FUN_0603c60c(s16 prev_row, s16 cur_row);

/* Moves the list cursor (0x060A4D00, visible rows 0..5) and scroll offset
 * (0x0607442E, up to 93) according to navigation command `cmd` (1=up, 2=down,
 * 5=top, 6=bottom), bounded by 0xFF sentinels in the entry table around
 * 0x060A49FC, then updates the highlight via FUN_0603c60c. */
void FUN_0603b98c(u16 cmd)
{
    volatile s16 *cur_row;
    volatile u16 *scroll_top;
    s16 row;
    s32 top;

    cur_row = (volatile s16 *)0x060A4D00;
    scroll_top = (volatile u16 *)0x0607442E;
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
        if (row < 5 && ((volatile s8 *)0x060A49FC)[top + row] != -1) {
            *cur_row = (s16)(*cur_row + 1);
            FUN_0603c60c((s16)(*cur_row - 1), *cur_row);
            return;
        }
        if (((volatile s8 *)0x060A49FC)[top + row] == -1 || top >= 93) {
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
               ((volatile s8 *)0x060A4A02)[*scroll_top] != -1) {
            *scroll_top = (u16)(*scroll_top + 1);
        }
        *cur_row = 0;
        while (*cur_row < 5 &&
               ((volatile s8 *)0x060A49FD)[(u32)(*scroll_top) + (s32)(*cur_row)] != -1) {
            *cur_row = (s16)(*cur_row + 1);
        }
        FUN_0603c60c((s16)(*cur_row + 1), *cur_row);
    }
}
