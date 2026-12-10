/* ROM 0x060AFED8 */
// @func 0x060AFED8 DECOMPILED
#include "sh2.h"

#define G_060C3BEC (*(u32 *)0x060C3BEC)
#define G_060C3C1C (*(u16 *)0x060C3C1C)
#define G_060C581C (*(u32 *)0x060C581C)
#define G_060C5840 (*(u32 *)0x060C5840)
#define G_060C58B4 (*(u32 *)0x060C58B4)
#define G_060C3BF4 (*(u32 *)0x060C3BF4)
#define G_060C4670 (*(u32 *)0x060C4670)
#define G_060C4668 (*(u32 *)0x060C4668)
#define G_060C466C (*(u32 *)0x060C466C)
#define G_060C3C08 (*(u32 *)0x060C3C08)
#define G_060C3C66 (*(u32 *)0x060C3C66)
#define G_060AFF80 (*(u16 *)0x060AFF80)

extern void FUN_06042e00(void);
extern void FUN_06042e04(void);
extern void FUN_060b769c(u32 *p);
extern void FUN_060a9b60(u32 *p, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void FUN_060a9c90(void);

void FUN_060afed8(u32 *param1, u16 *param2)
{
    u32 *ptr_c3bec;
    u32 *ptr_c4670;
    u32 *ptr_c4668;
    u32 *ptr_c466c;
    u32 *ptr_c3c66;
    u32 *ptr_c3c08;
    u32 *ptr_c581c;
    u32 *ptr_c5840;
    u32 *ptr_c58b4;
    u32 *ptr_c3c1c;
    u32 *ptr_c3bf4;
    u32 *entry;
    u32 entry_index;
    u32 shift_val;
    u32 word_val;
    u32 word_val2;
    u32 word_val3;
    u32 word_val4;
    u32 word_val5;

    ptr_c3bec = (u32 *)0x060C3BEC;
    ptr_c3c1c = (u32 *)0x060C3C1C;

    if ((s32)G_060C3C1C <= (s32)G_060C3BEC) {
        ptr_c581c = (u32 *)0x060C581C;
        ptr_c5840 = (u32 *)0x060C5840;
        ptr_c58b4 = (u32 *)0x060C58B4;
        FUN_06042e00();
        FUN_06042e04();
    }

    ptr_c3bf4 = (u32 *)0x060C3BF4;
    if ((G_060C3BF4 & 0x10) == 0) {
        FUN_060b769c(param1);
    }

    ptr_c4670 = (u32 *)0x060C4670;
    ptr_c4668 = (u32 *)0x060C4668;

    if ((s32)G_060C4668 < 80) {
        ptr_c466c = (u32 *)0x060C466C;
        ptr_c3c08 = (u32 *)0x060C3C08;
        ptr_c3c66 = (u32 *)0x060C3C66;

        shift_val = G_060C466C;
        shift_val <<= 2;
        shift_val <<= 2;
        shift_val <<= 1;
        word_val = G_060C3C08;
        FUN_060a9b60((u32 *)(shift_val + word_val), 0, 0, 0, 0, G_060AFF80);
        FUN_060a9c90();

        entry_index = G_060C466C;
        entry_index += 80;
        G_060C466C = entry_index;
        G_060C4668 = 0;
        G_060C4670 = (u32)ptr_c3c66;
    }

    entry = (u32 *)G_060C4670;
    entry += 32;
    G_060C4670 = (u32)entry;
    entry -= 32;

    word_val2 = G_060C4668;
    word_val2 += 1;
    G_060C4668 = word_val2;

    word_val3 = G_060C3BEC;
    word_val3 += 1;
    G_060C3BEC = word_val3;

    word_val4 = 9;
    *(u16 *)entry = (u16)word_val4;

    word_val5 = *param2++;
    *(u16 *)(entry + 20) = (u16)word_val5;

    word_val5 = *param2;
    *(u16 *)(entry + 22) = (u16)word_val5;
}
