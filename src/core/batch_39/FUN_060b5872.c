/* ROM 0x060B5872 */
// @func 0x060B5872 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b5b3e(u8 *obj);

s32 FUN_060b5872(u8 *obj)
{
    u8 *ctx;
    u8 **mgr_ptr;
    u8 *mgr;
    u32 active;
    u32 idx;
    s32 (*handler)(u8 *);
    s32 status;

    ctx = obj + 12;
    if (*(s32 *)(ctx + 80) == 4) {
        return *(s32 *)(ctx + 80);
    }

    mgr_ptr = (u8 **)0x060C46C8;
    mgr = *mgr_ptr;
    active = *(u32 *)(mgr + 168);
    if (active != 0 && active != (u32)obj) {
        return 7;
    }

    idx = *(u32 *)(ctx + 28);
    handler = *(s32 (**)(u8 *))(*mgr_ptr + 4 + (idx << 4));
    status = handler(ctx);

    if (status == 1) {
        *(u32 *)(*mgr_ptr + 168) = (u32)obj;
    } else if (status == 4) {
        if (*(u32 *)(*mgr_ptr + 168) == (u32)obj) {
            mgr = *mgr_ptr;
            *(u32 *)(mgr + 168) = 0;
            mgr = *mgr_ptr;
            *(u32 *)(mgr + 176) = 0;
            *(u32 *)(mgr + 172) = 0;
        }
    }

    *(s32 *)(ctx + 80) = status;
    return FUN_060b5b3e(obj);
}
