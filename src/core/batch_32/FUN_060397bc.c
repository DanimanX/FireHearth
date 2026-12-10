/* ROM 0x060397BC */
// @func 0x060397BC DECOMPILED
#include "sh2.h"

extern u32 FUN_06006830(u32 *ptr);
extern u32 FUN_06006da8(u32 a, u32 b, u32 c);
extern u32 FUN_06006648(u32 a);
extern void FUN_06042e00(u32 *ptr);
extern void FUN_06042e04(u32 val);
extern void FUN_06006952(u32 a, u32 b, u32 c);
extern void FUN_06006938(u32 a);

#define G_060A9020 (*(u32 *)0x060A9020)
#define G_060A902C (*(u32 *)0x060A902C)
#define G_060A4CD8 (*(u32 *)0x060A4CD8)
#define G_060A9050 (*(u32 *)0x060A9050)
#define G_060A4CD4 (*(u32 *)0x060A4CD4)
#define G_060A905C (*(u32 *)0x060A905C)
#define G_060A9080 (*(u32 *)0x060A9080)
#define G_060A4CE0 (*(u32 *)0x060A4CE0)
#define G_060A908C (*(u32 *)0x060A908C)
#define G_060A90B0 (*(u32 *)0x060A90B0)
#define G_060A4CDC (*(u32 *)0x060A4CDC)
#define G_060A90BC (*(u32 *)0x060A90BC)

void FUN_060397bc(void)
{
    u32 alloc_result;
    u32 node;
    u32 temp;
    u32 saved_node;

    alloc_result = FUN_06006830(&G_060A9020);

    node = FUN_06006da8(0, 0, 0);
    temp = FUN_06006648(node);
    G_060A4CD8 = temp;
    if (temp == 0) {
        FUN_06042e00(&G_060A902C);
        FUN_06042e04(0);
    }
    FUN_06006952(alloc_result, G_060A4CD8, node);
    FUN_06006938(alloc_result);

    alloc_result = FUN_06006830(&G_060A9050);

    node = FUN_06006da8(0, 0, 0);
    temp = FUN_06006648(node);
    G_060A4CD4 = temp;
    if (temp == 0) {
        FUN_06042e00(&G_060A905C);
        FUN_06042e04(0);
    }
    FUN_06006952(alloc_result, G_060A4CD4, node);
    FUN_06006938(alloc_result);

    alloc_result = FUN_06006830(&G_060A9080);

    node = FUN_06006da8(0, 0, 0);
    temp = FUN_06006648(node);
    G_060A4CE0 = temp;
    if (temp == 0) {
        FUN_06042e00(&G_060A908C);
        FUN_06042e04(0);
    }
    FUN_06006952(alloc_result, G_060A4CE0, node);
    FUN_06006938(alloc_result);

    alloc_result = FUN_06006830(&G_060A90B0);

    node = FUN_06006da8(0, 0, 0);
    temp = FUN_06006648(node);
    G_060A4CDC = temp;
    if (temp == 0) {
        FUN_06042e00(&G_060A90BC);
        FUN_06042e04(0);
    }
    FUN_06006952(alloc_result, G_060A4CDC, node);
    FUN_06006938(alloc_result);
}
