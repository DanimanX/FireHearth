/* ROM 0x060B5140 */
// @func 0x060B5140 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b553a(s32 err);
extern void gfs_get_file_info(u8 *handle, s32 a1, s32 a2, s32 a3, u32 *status_out);
extern s32 FUN_060bab2a(u8 *sub, u32 val);

/* Validates a handle, checks its status flags via gfs_get_file_info, stores arg1
 * at handle+0xA4 (sub+0x38 where sub = handle+0x6C), invokes FUN_060bab2a,
 * clears the error state via FUN_060b553a(0), and returns the result. */
s32 FUN_060b5140(u8 *handle, u32 arg1)
{
    u32 status;
    s32 ret;

    if (handle == (u8 *)0) {
        return FUN_060b553a(-11);
    }

    gfs_get_file_info(handle, 0, 0, 0, &status);
    if ((status & 0x40u) != 0) {
        return -17;
    }

    *(u32 *)(handle + 108 + 56) = arg1;
    ret = FUN_060bab2a(handle + 108, arg1);
    FUN_060b553a(0);
    return ret;
}
