/* ROM 0x060BB784 */
// @func 0x060BB784 DECOMPILED
#include "sh2.h"

extern s32 FUN_060bc0da(u8 *ctx);
extern s32 FUN_060bc656(u8 *param, u32 arg);

s32 FUN_060bb784(u8 *obj)
{
    u8 *ctx;
    u32 buf[5];
    u8 *buf_bytes;

    ctx = obj + 28;
    if (FUN_060bc0da(ctx) == 0) {
        return 8;
    }

    buf_bytes = (u8 *)buf;
    buf[0] = 3;
    buf[2] = 3;
    buf_bytes[16] = 0xFF;

    if (FUN_060bc656(buf_bytes, *(u32 *)(ctx + 28)) != 0) {
        return 8;
    }

    return 2;
}
