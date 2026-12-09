/* ROM 0x060B4814 */
// @func 0x060B4814 DECOMPILED
#include "sh2.h"

#define G_060B488C (*(u32 *)0x060B488C)
#define G_060B488A (*(u16 *)0x060B488A)
#define G_060B4890 (*(u32 *)0x060B4890)

extern s32 FUN_060ba26c(u32 arg0, u32 arg1, u32 arg2);
extern void FUN_060b553a(s32 code);

s32 FUN_060b4814(u32 param)
{
    u32 *work_base;
    u32 *entry;
    s32 result;

    work_base = (u32 *)(G_060B488C + G_060B488A);
    entry = (u32 *)*work_base;

    if (entry[2] == 0) {
        if (entry[0] == 1) {
            result = FUN_060ba26c(entry[1], param, entry[2]);
            if (result >= 0) {
                FUN_060b553a(0);
                return result;
            }
            FUN_060b553a(-9);
            return -9;
        }
        FUN_060b553a(-8);
        return -8;
    }

    FUN_060b553a(-8);
    return -8;
}
