/* ROM 0x06017A5A */
// @func 0x06017A5A DECOMPILED
#include "sh2.h"

extern s32 FUN_06017a20(u32 param);
extern void FUN_060167ca(u8 *obj);
extern void FUN_06016770(u8 *obj);

void FUN_06017a5a(u8 *obj)
{
    u8 *ctrl;
    s8 state;
    s8 idx;
    s8 off;
    s8 idx2;
    s8 off2;
    u8 *entry;
    s8 flag;

    ctrl = (u8 *)0x060A4854;
    if (*(s8 *)(ctrl + 5) != 0) {
        return;
    }
    if (*(s8 *)0x0609AB98 != 0) {
        return;
    }
    if (*(u32 *)(obj + 240) != 0) {
        return;
    }
    if (*(u32 *)(obj + 36) != 0) {
        return;
    }

    state = *(s8 *)(obj + 12);
    if (state == 16 || state == 10 || state == 11 || state == 12 || state == 13) {
        return;
    }

    idx = *(s8 *)(obj + 251);
    off = (s8)((idx * 5) << 1);
    if (*(s8 *)(0x060BFC53 + (s32)off) != 0) {
        return;
    }

    idx2 = *(s8 *)(obj + 250);
    off2 = (s8)((idx2 * 9) << 2);
    if (FUN_06017a20(*(u32 *)(0x0609AB30 + (s32)off2)) == 0) {
        return;
    }

    idx = *(s8 *)(obj + 251);
    flag = *(s8 *)(obj + 250);
    off = (s8)((idx * 5) << 1);
    entry = (u8 *)0x060BFC4A + (s32)off;

    if (flag == 0) {
        if ((*(s8 *)(entry + 5) & 1) != 0) {
            FUN_060167ca(obj);
            *(u8 *)(ctrl + 3) = 1;
            *(u16 *)ctrl = (u16)(*(u16 *)ctrl | 0x8000);
        } else {
            FUN_06016770(obj);
            *(u8 *)(obj + 16) = 1;
            *(u8 *)(obj + 17) = 1;
            *(u8 *)0x0609AC3C = 1;
        }
    } else {
        if ((*(s8 *)(entry + 5) & 1) != 0) {
            ((void (*)(u8 *))0x060167AE)(obj);
        }
    }
}
