/* ROM 0x060B03A4 */
// @func 0x060B03A4 DECOMPILED
#include "sh2.h"

extern void FUN_06042e00(u32 a, u32 b, u32 c);
extern void FUN_06042e04(void);
extern void FUN_060b769c(u32 arg);
extern void FUN_060a9b60(u32 dst, u32 src, u32 len);
extern void FUN_060a9c90(void);
extern void FUN_06055f78(u8 *dst, u32 src, u32 len);

void FUN_060b03a4(u32 arg0, u16 arg1, u16 arg2, u32 arg3, u16 arg4)
{
    u32 *count_ptr;
    u32 *buf_count_ptr;
    u32 *buf_off_ptr;
    u8 **buf_cur_ptr;
    u8 *cmd;
    u32 dst;

    count_ptr = (u32 *)0x060C3BEC;
    if ((s32)(*count_ptr) >= (s32)(*(u16 *)0x060C3C1C)) {
        FUN_06042e00(0x060C58B4, 0x060C586C, 0x060C581C);
        FUN_06042e04();
    }

    if (arg4 != 0xFFFF && (s32)arg4 >= (s32)(*(u16 *)0x060C3C20)) {
        FUN_06042e00(0x060C58B4, 0x060C586C, 0x060C5730);
        FUN_06042e04();
    }

    if (*(u32 *)0x060C3BF4 != 0) {
        FUN_060b769c(arg0);
    }

    buf_cur_ptr = (u8 **)0x060C4670;
    buf_count_ptr = (u32 *)0x060C4668;
    if ((s32)(*buf_count_ptr) >= 80) {
        buf_off_ptr = (u32 *)0x060C466C;
        dst = *(u32 *)0x060C3C08 + ((*buf_off_ptr) << 5);
        FUN_060a9b60(dst, 0x060C3C66, 2560);
        FUN_060a9c90();
        *buf_off_ptr += 80;
        *buf_count_ptr = 0;
        *buf_cur_ptr = (u8 *)0x060C3C66;
    }

    cmd = *buf_cur_ptr;
    *buf_cur_ptr = cmd + 32;
    (*buf_count_ptr)++;
    (*count_ptr)++;

    *(u16 *)(cmd + 0) = 4;
    *(u16 *)(cmd + 4) = arg1;
    if ((arg1 & 56) == 8) {
        *(u16 *)(cmd + 6) = (u16)((arg2 << 2) + *(u16 *)0x060C3C2C);
    } else {
        *(u16 *)(cmd + 6) = arg2;
    }

    FUN_06055f78(cmd + 12, arg3, 16);

    if (arg4 == 0xFFFF) {
        *(u16 *)(cmd + 28) = 0;
    } else {
        *(u16 *)(cmd + 28) = (u16)(*(u16 *)0x060C3C64 + arg4);
    }
}
