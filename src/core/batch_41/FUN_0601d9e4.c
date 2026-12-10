/* ROM 0x0601D9E4 */
// @func 0x0601D9E4 DECOMPILED
#include "sh2.h"

extern s32 FUN_0601dbae(s32 id);

s32 FUN_0601d9e4(s16 *param)
{
    s16 *flag_ptr;
    s16 flag_val;
    s16 *p;
    s32 i;
    s32 ret;
    s16 entry;
    s32 bit15;

    flag_ptr = (s16 *)0x0607AF5E;
    flag_val = *flag_ptr;
    if (flag_val < 0) {
        if ((flag_val & 0x7FFF) == param[0]) {
            *flag_ptr = 0;
            return 1;
        }
    }

    p = param + 2;
    ret = -1;
    for (i = 0; i < 3; i++) {
        entry = *p++;
        if (entry == -1) {
            return ret;
        }
        bit15 = ((s32)entry >> 15) & 1;
        if ((s16)FUN_0601dbae(entry & 0x7FFF) != bit15) {
            return 0;
        }
        ret = 1;
    }

    return ret;
}
