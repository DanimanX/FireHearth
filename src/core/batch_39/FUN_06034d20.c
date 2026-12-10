/* ROM 0x06034D20 */
// @func 0x06034D20 DECOMPILED
#include "sh2.h"

extern void FUN_0602c84c(s32 a, s32 b, s32 c);

void FUN_06034d20(s16 cmd)
{
    u8 *log_idx_ptr;
    u8 idx;
    s16 *cursor_ptr;
    u16 *scroll_ptr;
    s32 cur;
    s32 scroll;

    *(u16 *)0x06074430 = 0x0755;
    log_idx_ptr = (u8 *)0x0607AF8C;
    idx = *log_idx_ptr;
    *log_idx_ptr = (u8)(idx + 1);
    ((u32 *)0x060A6CE8)[idx] = 0x00020755;

    cursor_ptr = (s16 *)0x060A49D2;
    scroll_ptr = (u16 *)0x0607442E;
    cur = (s32)(*cursor_ptr);
    scroll = (s32)(*scroll_ptr);

    if (cmd == 1) {
        if (cur > 0) {
            (*cursor_ptr)--;
            FUN_0602c84c(0, 15, 0);
        } else if (scroll > 0) {
            (*scroll_ptr)--;
            FUN_0602c84c(0, 15, 0);
        }
    } else if (cmd == 2) {
        if (cur < 5 && *(s8 *)(0x060A49FC + scroll + cur) != -1) {
            (*cursor_ptr)++;
            FUN_0602c84c(0, 15, 0);
        } else if (*(s8 *)(0x060A49FD + scroll + cur) != -1 && scroll < 93) {
            (*scroll_ptr)++;
            FUN_0602c84c(0, 15, 0);
        }
    } else if (cmd == 5) {
        *cursor_ptr = 0;
        *scroll_ptr = 0;
        FUN_0602c84c(0, 15, 0);
    } else if (cmd == 6) {
        *scroll_ptr = 0;
        while ((s32)(*scroll_ptr) < 93 && *(s8 *)(0x060A4A02 + (u32)(*scroll_ptr)) != -1) {
            (*scroll_ptr)++;
        }
        *cursor_ptr = 0;
        while (*cursor_ptr < 5 && *(s8 *)(0x060A49FD + (u32)(*scroll_ptr) + (s32)(*cursor_ptr)) != -1) {
            (*cursor_ptr)++;
        }
        FUN_0602c84c(0, 15, 0);
    }

    *(u16 *)0x06074430 = 0x079E;
    idx = *log_idx_ptr;
    *log_idx_ptr = (u8)(idx + 1);
    ((u32 *)0x060A6CE8)[idx] = 0x0002079E;
}
