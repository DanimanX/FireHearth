/* ROM 0x060AFFC4 */
// @func 0x060AFFC4 DECOMPILED
#include "sh2.h"

#define G_060C3BEC (*(u32 *)0x060C3BEC)
#define G_060C3C1C (*(u16 *)0x060C3C1C)
#define G_060C581C (*(u32 *)0x060C581C)
#define G_060C584C (*(u32 *)0x060C584C)
#define G_060C58B4 (*(u32 *)0x060C58B4)
#define G_060C3BF4 (*(u32 *)0x060C3BF4)
#define G_060C4670 (*(u32 *)0x060C4670)
#define G_060C4668 (*(u32 *)0x060C4668)
#define G_060C466C (*(u32 *)0x060C466C)
#define G_060C3C08 (*(u32 *)0x060C3C08)
#define G_060C3C66 (*(u32 *)0x060C3C66)
#define G_060B0074 (*(u16 *)0x060B0074)

extern void FUN_06042e00(void);
extern void FUN_06042e04(void);
extern void FUN_060b769c(void);
extern void FUN_060a9b60(u32, u32, u32, u32, u32, u32);
extern void FUN_060a9c90(void);

void FUN_060affc4(u32 *param_a, u16 *param_b)
{
    u32 *pool_val;
    u32 counter;
    u32 threshold;
    u32 *dest;
    u32 *src;
    u32 *ptr;

    if ((u32)G_060C3C1C < G_060C3BEC) {
        G_060C581C = 0;
        G_060C584C = 0;
        G_060C58B4 = 0;
        FUN_06042e00();
        FUN_06042e04();
    }

    if (G_060C3BF4 != 0) {
        FUN_060b769c();
    }

    counter = G_060C4668;
    if (counter < 80) {
        ptr = (u32 *)G_060C466C;
        dest = (u32 *)(G_060C466C + ((G_060C466C * 4) * 4));
        src = (u32 *)G_060C3C08;
        FUN_060a9b60((u32)dest, G_060C3C66, 80, (u32)src, G_060C3C66, G_060B0074);
        FUN_060a9c90();
        G_060C466C = G_060C466C + 80;
        G_060C4668 = 0;
        G_060C4670 = G_060C3C66;
    }

    ptr = (u32 *)G_060C4670;
    dest = ptr + 32;
    G_060C4670 = (u32)dest;
    G_060C4668 = G_060C4668 + 1;
    G_060C3BEC = G_060C3BEC + 1;

    *(u16 *)dest = 8;
    src = (u32 *)param_b;
    *(u16 *)(dest + 12) = *src++;
    *(u16 *)(dest + 14) = *src++;
    *(u16 *)(dest + 20) = *src++;
    *(u16 *)(dest + 22) = *src;
}
