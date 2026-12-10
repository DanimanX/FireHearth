/* ROM 0x0604158A */
// @func 0x0604158A DECOMPILED
#include "sh2.h"

extern u32 FUN_06055958(u32 count, u32 ptr);
extern u32 FUN_06055ab4(u32 count, u32 ptr);
extern u32 FUN_0601dbae(u32 index, u32 value);
extern u32 FUN_060b4814(u32 count, u32 ptr);
extern u32 FUN_06006830(u32 ptr);
extern u32 FUN_06006da8(u32 ptr, u32 b, u32 c);
extern u32 FUN_06006952(u32 ptr, u32 b, u32 c);
extern void FUN_06006938(u32 ptr);

#define HIGH_WORK_RAM ((u8 *)0x0607A884)
#define HIGH_WORK_RAM_2 ((u8 *)0x0607A88E)
#define HIGH_WORK_RAM_3 (*(u32 *)0x060A4904)

void FUN_0604158a(u32 ptr)
{
    u32 count;
    u32 i;
    u32 result;
    u32 alloc_result;
    u8 *work_base;
    u8 *work_base2;

    count = 10;
    FUN_06055958(count, ptr);

    work_base = HIGH_WORK_RAM;
    work_base[2] = (u8)(count + 48);

    FUN_06055ab4(count, ptr);
    work_base[3] = (u8)(count + 48);

    work_base2 = HIGH_WORK_RAM_2;
    i = 9;
    do {
        result = FUN_0601dbae(i << 1, *(u16 *)(work_base2 + (i << 1)));
        i = i - 1;
    } while ((s32)i >= 0);

    result = FUN_060b4814(i + 48, (u32)work_base);
    if ((s32)result < 0) {
        work_base[4] = 48;
    }

    result = FUN_060b4814(0, (u32)work_base);
    if ((s32)result >= 0) {
        alloc_result = FUN_06006830((u32)work_base);
        if (alloc_result != 0) {
            result = FUN_06006da8(alloc_result, 0, 0);
            FUN_06006952(alloc_result, result, HIGH_WORK_RAM_3);
        }
        FUN_06006938(alloc_result);
    }
}
