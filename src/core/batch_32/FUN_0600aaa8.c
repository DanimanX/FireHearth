/* ROM 0x0600AAA8 */
// @func 0x0600AAA8 DECOMPILED
#include "sh2.h"

#define G_0600ABD4 (*(u32 *)0x0600ABD4)

extern void FUN_0602c84c(u32 arg0, u32 arg1, u32 arg2);
extern void FUN_0601cf8c(u32 arg0, u32 arg1);
extern void FUN_0601d0a6(u32 arg0, u32 arg1);
extern void HIGH_WORK_RAM(u32 arg0, u32 arg1);

void FUN_0600aaa8(u32 *param)
{
    u32 mode;
    u32 result;

    mode = *(u16 *)((u8 *)G_0600ABD4 + (u32)param);

    switch (mode) {
    case 0:
        FUN_0602c84c(0, 9, 0);
        result = 1;
        break;
    case 1:
        FUN_0602c84c(0, 9, 0);
        result = 10;
        break;
    case 2:
        FUN_0602c84c(0, 7, 0);
        result = 1;
        FUN_0601d0a6(result, 0);
        return;
    case 3:
        FUN_0602c84c(0, 7, 0);
        result = 3;
        FUN_0601d0a6(result, 0);
        return;
    case 4:
        FUN_0602c84c(0, 7, 0);
        result = 1;
        break;
    case 5:
        FUN_0602c84c(0, 7, 0);
        result = 3;
        break;
    default:
        return;
    }

    FUN_0601cf8c(result, 0);
}
