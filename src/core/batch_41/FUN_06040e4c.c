/* ROM 0x06040E4C */
// @func 0x06040E4C DECOMPILED
#include "sh2.h"

extern void FUN_0602c84c(s32 a, s32 b, s32 c);
extern void FUN_060190e0(void);
extern void FUN_06030a0c(s32 sel);
extern void FUN_06005b24(void);
extern void FUN_06040d1a(void);

s32 FUN_06040e4c(s16 *win, s16 count)
{
    s16 *cursor;
    u16 *pad_ptr;
    s16 sel;
    s16 delta;

    *(s8 *)0x060A6960 = 1;
    *(s8 *)0x060A6961 = 0;

    cursor = (s16 *)0x060A695C;
    cursor[0] = (s16)(win[2] - 2);
    cursor[1] = (s16)(win[3] + win[11] - (count << 4));

    sel = 0;
    if (*(s8 *)0x060A48FA != 0) {
        sel = *(s8 *)0x060BFC30;
    }

    pad_ptr = (u16 *)0x060A13D2;
    for (;;) {
        delta = 0;
        if ((*pad_ptr & 1) != 0) {
            delta = (s16)(delta - 1);
        }
        if ((*pad_ptr & 2) != 0) {
            delta = (s16)(delta + 1);
        }

        if (delta != 0) {
            sel = (s16)(sel + delta);
            if (sel < 0) {
                sel = (s16)(sel + count);
            }
            if (sel >= count) {
                sel = 0;
            }
            FUN_0602c84c(0, 15, 1);
        }

        if (*(s8 *)0x060A48FA != 0) {
            *(s8 *)0x060BFC30 = (s8)sel;
            FUN_060190e0();
            FUN_06030a0c(sel);
        }

        cursor[1] = (s16)(win[3] + win[11] - ((count - sel) << 4));
        FUN_06005b24();

        if (*(s8 *)0x060BFBB8 != 0 &&
            *(u32 *)0x060A4928 != 0 &&
            *(s8 *)0x060BFC49 == 0) {
            break;
        }
        if ((*pad_ptr & 112) != 0) {
            break;
        }
    }

    FUN_0602c84c(0, 3, 0);
    FUN_06040d1a();
    *(s8 *)0x060A6960 = -1;
    return (s32)sel;
}
