/* ROM 0x060B022C */
// @func 0x060B022C DECOMPILED
#include "sh2.h"

#define G_060C3C1C (*(u32 *)0x060C3C1C)
#define G_060C3BEC (*(u32 *)0x060C3BEC)
#define G_060C581C (*(u32 *)0x060C581C)
#define G_060C5860 (*(u32 *)0x060C5860)
#define G_060C58B4 (*(u32 *)0x060C58B4)
#define G_060C3C20 (*(u32 *)0x060C3C20)
#define G_060C5730 (*(u32 *)0x060C5730)
#define G_060C3BF4 (*(u32 *)0x060C3BF4)
#define G_060C4670 (*(u32 *)0x060C4670)
#define G_060C4668 (*(u32 *)0x060C4668)
#define G_060C466C (*(u32 *)0x060C466C)
#define G_060C3C08 (*(u32 *)0x060C3C08)
#define G_060C3C66 (*(u32 *)0x060C3C66)
#define G_060C3C2C (*(u32 *)0x060C3C2C)

extern void FUN_06042e00(u32, u32, u32);
extern void FUN_06042e04(void);
extern void FUN_060b769c(u32);
extern void FUN_060a9b60(u32, u32, u32, u32);
extern void FUN_060a9c90(void);

void FUN_060b022c(u32 arg_r4, u32 arg_r5, u32 arg_r6, u32 arg_r7)
{
    u32 local_0;
    u32 local_4;
    u32 local_8;
    u32 local_c;
    u32 threshold;
    u32 counter;
    u32 ptr_a;
    u32 ptr_b;
    u32 ptr_c;
    u32 ptr_d;
    u32 result;
    u32 temp;
    u32 val;

    local_0 = arg_r6;
    local_4 = arg_r5;
    local_8 = arg_r4;
    local_c = arg_r7;

    threshold = G_060C3C1C;
    counter = G_060C3BEC;

    if (counter >= threshold) {
        ptr_a = G_060C581C;
        ptr_b = G_060C5860;
        ptr_c = G_060C58B4;
        FUN_06042e00(ptr_a, ptr_b, ptr_c);
        FUN_06042e04();
    }

    if (local_0 != 0xFFFF) {
        ptr_d = G_060C3C20;
        val = G_060C3C20;
        if (val >= local_0) {
            ptr_a = G_060C5730;
            ptr_b = G_060C5860;
            ptr_c = G_060C58B4;
            FUN_06042e00(ptr_a, ptr_b, ptr_c);
            FUN_06042e04();
        }
    }

    ptr_b = G_060C3BF4;
    if (ptr_b != 0) {
        FUN_060b769c(local_8);
    }

    ptr_c = G_060C4670;
    ptr_a = G_060C4668;
    temp = G_060C4668;

    if (temp >= 80) {
        ptr_d = G_060C466C;
        val = G_060C466C;
        val = val << 2;
        val = val << 2;
        val = val << 1;
        ptr_b = G_060C3C08;
        temp = G_060C3C08;
        ptr_a = G_060C3C66;
        val = val + temp;
        FUN_060a9b60(ptr_a, ptr_b, val, local_0);
        FUN_060a9c90();
        temp = G_060C466C;
        temp = temp + 80;
        G_060C466C = temp;
        G_060C4668 = 0;
        G_060C4670 = G_060C3C66;
    }

    temp = G_060C4670;
    temp = temp + 32;
    G_060C4670 = temp;
    temp = temp - 32;
    val = G_060C4668;
    val = val + 1;
    G_060C4668 = val;
    counter = G_060C3BEC;
    counter = counter + 1;
    G_060C3BEC = counter;

    *(u16 *)temp = 5;
    *(u16 *)(temp + 4) = local_4;

    val = local_4;
    val = val & 56;
    if (val == 8) {
        val = local_0;
        val = val << 2;
        temp = G_060C3C2C;
        result = val + temp;
    } else {
        result = 0;
    }
}
