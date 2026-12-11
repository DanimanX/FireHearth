/* Translation unit tu_06034d20 (0x06034D20..0x06034FEC) */
#include "sh2.h"

extern void FUN_0602c84c(void);
extern void FUN_0603049c(void);
extern void FUN_06031654(void);
extern void FUN_060313be(void);
extern void FUN_06042e00(void);
extern void FUN_060aeb48(void);
extern void FUN_06027d86(void);

#define TRACE_LOG(val) (((volatile u32 *)0x060A6CE8)[(*(volatile u8 *)0x0607AF8C)++] = (val))

/* @func 0x06034D20 DECOMPILED */
void FUN_06034d20(s16 cmd)
{
    u8 *log_idx_ptr;
    u8 idx;
    s16 *cursor_ptr;
    u16 *scroll_ptr;
    s32 cur;
    s32 scroll;

    *(volatile u16 *)0x06074430 = 0x0755;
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
            ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)(0, 15, 0);
        } else if (scroll > 0) {
            (*scroll_ptr)--;
            ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)(0, 15, 0);
        }
    } else if (cmd == 2) {
        if (cur < 5 && *(s8 *)(0x060A49FC + scroll + cur) != -1) {
            (*cursor_ptr)++;
            ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)(0, 15, 0);
        } else if (*(s8 *)(0x060A49FD + scroll + cur) != -1 && scroll < 93) {
            (*scroll_ptr)++;
            ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)(0, 15, 0);
        }
    } else if (cmd == 5) {
        *cursor_ptr = 0;
        *scroll_ptr = 0;
        ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)(0, 15, 0);
    } else if (cmd == 6) {
        *scroll_ptr = 0;
        while ((s32)(*scroll_ptr) < 93 && *(s8 *)(0x060A4A02 + (u32)(*scroll_ptr)) != -1) {
            (*scroll_ptr)++;
        }
        *cursor_ptr = 0;
        while (*cursor_ptr < 5 && *(s8 *)(0x060A49FD + (u32)(*scroll_ptr) + (s32)(*cursor_ptr)) != -1) {
            (*cursor_ptr)++;
        }
        ((void (*)(s32, s32, s32))(void *)FUN_0602c84c)(0, 15, 0);
    }

    *(volatile u16 *)0x06074430 = 0x079E;
    idx = *log_idx_ptr;
    *log_idx_ptr = (u8)(idx + 1);
    ((u32 *)0x060A6CE8)[idx] = 0x0002079E;
}

/* @func 0x06034E8C DECOMPILED */
void FUN_06034e8c(s16 arg0)
{
    u32 saved_handle;
    u32 result;
    s32 wait_result;

    *(volatile u16 *)0x06074430 = 0x07AB;
    TRACE_LOG(0x000207AB);

    TRACE_LOG(0x000207AC);
    saved_handle = ((u32 (*)(void))(void *)FUN_0603049c)();

    TRACE_LOG(0x000207AE);
    result = ((u32 (*)(s32))(void *)FUN_06031654)(*(s8 *)(0x060A49FC + arg0 + *(volatile u16 *)0x0607442E));

    wait_result = ((s32 (*)(u32, u32))(void *)FUN_060313be)(result, saved_handle);
    if (wait_result < 0) {
        TRACE_LOG(0x000207B0);
        ((void (*)(u32, ...))(void *)FUN_06042e00)(0x060A8E34);
        do {
            ((void (*)(void))(void *)FUN_060aeb48)();
        } while ((*(volatile u16 *)0x060A13D2 & 0x0080) == 0);
        (*(void (* volatile *)(void))0x0600026C)();
    }

    TRACE_LOG(0x000207BC);
    *(volatile u16 *)0x060BFBCC = ((u16 (*)(u16, s32))(void *)FUN_06027d86)(*(volatile u16 *)0x060BFBCC, 1);

    TRACE_LOG(0x000207BE);
    *(volatile u16 *)0x060BFBCE = 1;

    TRACE_LOG(0x000207C0);
    *(volatile u16 *)0x06074430 = 0x07C1;
    TRACE_LOG(0x000207C1);
}
