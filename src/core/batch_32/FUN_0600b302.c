/* ROM 0x0600B302 */
// @func 0x0600B302 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b1bbc(s32);
extern s32 FUN_060b1b94(s32);

#define G_060B392 (*(u16 *)0x060B392)

s32 FUN_0600b302(s32 arg1, s32 arg2)
{
    s32 result;
    s32 call_result;
    s32 sum;

    if (arg1 == 0) {
        result = arg2;
    } else {
        call_result = FUN_060b1bbc(arg1);
        call_result = FUN_060b1b94(call_result);
        call_result = FUN_060b1b94(arg1);
        sum = call_result + 0x10000;
        sum = sum + (s32)(s16)G_060B392;
        result = (s32)(s16)(sum >> 16);
    }
    return result;
}
