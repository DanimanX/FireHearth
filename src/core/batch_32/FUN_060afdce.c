/* ROM 0x060AFDCE */
// @func 0x060AFDCE DECOMPILED
#include "sh2.h"

#define G_060C3BEC (*(u32 *)0x060C3BEC)
#define G_060C3C1C (*(u32 *)0x060C3C1C)
#define G_060C581C (*(u32 *)0x060C581C)
#define G_060C5830 (*(u32 *)0x060C5830)
#define G_060C58B4 (*(u32 *)0x060C58B4)
#define G_060C3BF4 (*(u32 *)0x060C3BF4)
#define G_060C4670 (*(u32 *)0x060C4670)
#define G_060C4668 (*(u32 *)0x060C4668)
#define G_060C466C (*(u32 *)0x060C466C)
#define G_060C3C08 (*(u32 *)0x060C3C08)
#define G_060C3C66 (*(u32 *)0x060C3C66)
#define G_060C3BD4 (*(u32 *)0x060C3BD4)
#define G_060C3BD8 (*(u32 *)0x060C3BD8)
#define G_060AFE80 (*(u16 *)0x060AFE80)

extern void FUN_06042e00(void);
extern void FUN_06042e04(void);
extern void FUN_060b769c(u32 *p);
extern void FUN_060a9b60(u32 offset, u32 base, u32 val, u32 arg3, u32 arg4);
extern void FUN_060a9c90(u32 arg);

void FUN_060afdce(u32 *param_a, u32 *param_b)
{
    u32 *ptr_c3bec = (u32 *)0x060C3BEC;
    u32 *ptr_c3c1c = (u32 *)0x060C3C1C;
    u32 counter_val;
    u32 threshold;
    u32 *ptr_c3bf4;
    u32 *ptr_c4670;
    u32 *ptr_c4668;
    u32 *ptr_c466c;
    u32 *ptr_c3c08;
    u32 *ptr_c3c66;
    u32 *ptr_c3bd4;
    u32 *ptr_c3bd8;
    u32 *saved_a;
    u32 *saved_b;
    u32 *elem_ptr;
    u32 offset;
    u32 base;
    u32 val;
    u32 tmp;
    u16 data_lo;
    u16 data_hi;

    saved_a = param_a;
    saved_b = param_b;

    counter_val = G_060C3BEC;
    threshold = *(u16 *)G_060C3C1C;

    if ((s32)counter_val >= (s32)threshold) {
        FUN_06042e00();
        FUN_06042e04();
    }

    ptr_c3bf4 = (u32 *)0x060C3BF4;
    if (G_060C3BF4 != 0) {
        FUN_060b769c(saved_a);
    }

    ptr_c4670 = (u32 *)0x060C4670;
    ptr_c4668 = (u32 *)0x060C4668;

    if ((s32)G_060C4668 >= (s32)80) {
        ptr_c466c = (u32 *)0x060C466C;
        ptr_c3c08 = (u32 *)0x060C3C08;
        ptr_c3c66 = (u32 *)0x060C3C66;

        offset = G_060C466C;
        base = G_060C3C08;
        val = G_060AFE80;

        offset = offset * 4;
        offset = offset * 4;
        offset = offset * 2;

        FUN_060a9b60(base + offset, val, 0, (u32)ptr_c3c66, 0);
        FUN_060a9c90(0);

        G_060C466C = G_060C466C + 80;
        G_060C4668 = 0;
        G_060C4670 = (u32)ptr_c3c66;
    }

    elem_ptr = (u32 *)(G_060C4670 + 32);
    G_060C4670 = (u32)elem_ptr;
    G_060C4668 = G_060C4668 + 1;
    G_060C3BEC = G_060C3BEC + 1;

    tmp = (u32)(elem_ptr - 32);
    *(u16 *)tmp = 10;

    data_lo = *saved_b;
    saved_b++;
    data_hi = *saved_b;

    ptr_c3bd4 = (u32 *)0x060C3BD4;
    ptr_c3bd8 = (u32 *)0x060C3BD8;

    *(u16 *)(elem_ptr + 12) = data_lo;
    G_060C3BD4 = (u32)(s16)data_lo;

    *(u16 *)(elem_ptr + 14) = data_hi;
    G_060C3BD8 = (u32)data_hi;
}
