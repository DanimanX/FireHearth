/* ROM 0x060B4724 */
// @func 0x060B4724 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b553a(u32 arg);
extern u32 FUN_060b48c4(void);
extern u32 FUN_060b4ae8(u32 arg0, u32 arg1, u32 arg2, u32 arg3);

#define HIGH_WORK_RAM (*(u32 *)0x060C46C8)
#define OFFSET_00A0   (*(u16 *)0x060B4764)
#define PTR_FUN_A324  (*(u32 *)0x060B4774)

u32 FUN_060b4724(u32 param_r5)
{
    u32 result;
    u32 base;
    u32 flag;
    u32 *sp;

    if (param_r5) {
        base = HIGH_WORK_RAM;
        flag = *(u32 *)(base + OFFSET_00A0);
        if (!(flag & 1)) {
            result = FUN_060b553a(0xFFFFFFFE);
            return result;
        }
        result = ((u32 (*)(void))PTR_FUN_A324)();
        if ((s32)result >= 0) {
            return result;
        }
        FUN_060b553a(0);
        return result;
    }

    result = FUN_060b48c4();
    if (!result) {
        base = HIGH_WORK_RAM;
        return *(u32 *)(base + OFFSET_00A0);
    }

    sp = (u32 *)__builtin_frame_address(0);
    FUN_060b4ae8(0, sp + 1, result, 0);
    return 0;
}
