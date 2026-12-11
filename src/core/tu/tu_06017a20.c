/* Translation unit tu_06017a20 (0x06017A20..0x06017ED0, 1200 bytes) */
#include "sh2.h"

extern void FUN_060167ca(u8 *obj);
extern void FUN_06016770(u8 *obj);
extern void FUN_060167f0(u8 *obj);

#define G_0609AB98 (*(volatile u8 *)0x0609AB98)
#define G_060BFBCC (*(volatile u16 *)0x060BFBCC)
#define G_0609AB30 0x0609AB30u
#define G_060A4854 (*(volatile u16 *)0x060A4854)
#define G_0609AB0B (*(volatile u8 *)0x0609AB0B)

/* @func 0x06017A20 MATCHING */
s32 FUN_06017a20(u32 v)
{
    v &= 0x7F;

    return (v != 8 && (v < 16 || v > 23)) ? 0 : 1;
}

/* @func 0x06017A5A DECOMPILED */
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

/* @func 0x06017D86 MATCHING */
u32 FUN_06017d86(u32 v)
{
    u8 lo = (u8)(v & 0x7f);
    u8 hi = (u8)((v >> 24) & 0x0f);

    return (hi == 0x0f && lo >= 24 && lo <= 31) ? 1 : 0;
}

/* @func 0x06017DB2 MATCHING */
void FUN_06017db2(u32 packed, u8 *lo, u8 *hi)
{
    *lo = (u8)(packed & 7u);
    *hi = (u8)((packed >> 24) & 15u);
}

/* @func 0x06017DCC DECOMPILED */
void FUN_06017dcc(u8 *obj)
{
    u8 kind = *(u8 *)(obj + 12);

    if (G_0609AB98 != 0)
        return;
    if (*(u32 *)(obj + 0x00F0) != 0)
        return;
    if (G_060BFBCC == 29)
        return;
    if (*(u32 *)(obj + 36) != 0)
        return;
    if (kind == 17 || kind == 10 || kind == 11 || kind == 12 || kind == 13)
        return;

    if (FUN_06017d86(*(volatile u32 *)(G_0609AB30
                                        + (s32)(s8)(u8)(*(u8 *)(obj + 0x00FA) * 36u))) == 0)
        return;

    FUN_060167f0(obj);

    if (*(u8 *)(obj + 0x00FA) != 0)
        return;

    G_060A4854 |= 0x8000;
    G_0609AB0B = 1;
}
