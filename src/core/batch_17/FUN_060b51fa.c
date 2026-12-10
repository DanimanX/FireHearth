/* ROM 0x060B51FA */
// @func 0x060B51FA DECOMPILED
#include "sh2.h"

extern s32 FUN_060b553a(s32);
extern void gfs_get_file_info(u32, u32, u32, u32, u32 *);
extern u32 FUN_060bab54(u32, u32);

/* Wraps the four-argument gfs_get_file_info with a two-word scratch block: the
 * second argument is kept at sp+4 and the address of sp+0 is passed as the
 * 5th argument (r7 is zeroed, the pointer goes on the stack). A null handle
 * is turned into error -11 through FUN_060b553a. Bit 6 of the word
 * gfs_get_file_info wrote at sp+0 reports error -17; otherwise the handle field at
 * +108 is passed with the saved argument to FUN_060bab54 and the result is
 * both stored at sp+4 and returned after a FUN_060b553a(0) call. */
s32 FUN_060b51fa(u32 handle, u32 arg)
{
    u32 buf[2];

    if (handle == 0)
        return FUN_060b553a(-11);

    buf[1] = arg;
    gfs_get_file_info(handle, 0, 0, 0, &buf[0]);

    if ((buf[0] & 64) != 0)
        return -17;

    buf[1] = FUN_060bab54(handle + 108, buf[1]);
    FUN_060b553a(0);
    return (s32)buf[1];
}
