/* ROM 0x06006B20 */
// @func 0x06006B20 DECOMPILED
#include "sh2.h"

extern s32 FUN_06056354(const void *a, const void *b);
extern void FUN_06006a50(void);
extern void FUN_06056368(void *dst, const void *src);
extern s32 FUN_060b4814(const void *name);
extern s32 FUN_060b4724(s32 fid, void *dir_info);
extern void FUN_06006c9c(s32 count);
extern s32 FUN_060b47c2(void *dir_info);

static s32 helper_06006a90(u8 *name, s32 ignore_err)
{
    u8 *cur_name;
    u32 *dir_info;
    s32 res;

    cur_name = (u8 *)0x0608F090;
    if ((s8)*cur_name != 0 && (s8)*name == (s8)*cur_name) {
        if (FUN_06056354(cur_name, name) == 0) {
            return 0;
        }
    }

    FUN_06006a50();
    *(s16 *)0x0608F0A2 = 0;
    FUN_06056368(cur_name, name);

    dir_info = (u32 *)0x06086984;
    dir_info[0] = 1;
    dir_info[2] = 0x06086990;
    dir_info[1] = 0x05A0;

    res = FUN_060b4814(name);
    if (ignore_err == 0 && res < 0) {
        return res;
    }

    res = FUN_060b4724(res, dir_info);
    if (ignore_err == 0 && res < 0) {
        return res;
    }

    *(s16 *)0x0608F0A2 = (s16)res;
    FUN_06006c9c(res);
    return FUN_060b47c2(dir_info);
}

s32 FUN_06006b20(u8 *name)
{
    return helper_06006a90(name, 0);
}
