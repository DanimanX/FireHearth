/* ROM 0x060B568C */
// @func 0x060B568C DECOMPILED
#include "sh2.h"

extern s32 FUN_060bb8e2(s32 a, s32 b);
extern s32 FUN_060bc468(void);
extern u32 FUN_060b546e(void);
extern u32 FUN_060b5638(u32 a, u32 *rec, s32 c);
extern s32 FUN_060b4c60(u32 handle, s32 sectors, u32 buf, s32 size);
extern void FUN_060b52c0(u32 *info);
extern s32 FUN_06056708(u32 a, u32 b, s32 len);
extern void FUN_060b4954(u32 handle);

s32 FUN_060b568c(u32 buf)
{
    s32 st;
    u32 err_info[3];
    u32 rec[3];
    u8 *rec_bytes;
    u32 handle;
    s32 res;

    st = FUN_060bb8e2(0, 0);
    if (st == 4) {
        return -2;
    }
    if (st == 5) {
        return -1;
    }
    if (st == 6) {
        return -25;
    }

    rec[0] = (u32)(FUN_060bc468() + 166);
    res = 2048;
    rec[1] = 2048;
    rec_bytes = (u8 *)rec;
    rec_bytes[10] = 0;
    rec_bytes[11] = 0;
    rec_bytes[8] = 0;
    rec_bytes[9] = 0;

    handle = FUN_060b5638(FUN_060b546e(), rec, 0);
    if (handle != 0) {
        if (FUN_060b4c60(handle, 1, buf, 2048) != 2048) {
            return -1;
        }
        FUN_060b52c0(err_info);
        res = (s32)err_info[2];
    }

    if (res == 0) {
        if (FUN_06056708(buf, 0x060C58C4, 6) != 0) {
            res = -3;
        }
    }

    FUN_060b4954(handle);
    return res;
}
