/* ROM 0x06006830 */
// @func 0x06006830 DECOMPILED
#include "sh2.h"

extern void FUN_06042e00(u32 fmt, ...);
extern void FUN_06042e04(void);
extern u32 FUN_060b4814(u32 filename);
extern u32 FUN_060b48c4(u32 fid);
extern void FUN_06006e04(u32 msg, u32 detail);
extern void FUN_06055fbc(u32 dst, s32 val, u32 len);
extern void FUN_060b5140(u32 handle, s32 param);
extern void FUN_060b51fa(u32 handle, s32 param);

u8 *FUN_06006830(u32 filename)
{
    u8 *slot;
    u8 *end;
    s32 idx;
    u32 fid;
    u32 handle;
    s32 offset;
    u32 buf;

    slot = (u8 *)0x06083F88;
    end = slot + 80;
    idx = 0;

    while (slot < end) {
        if (*(u32 *)(slot + 12) == 0) {
            break;
        }
        slot += 20;
        idx++;
    }

    if (slot >= end) {
        FUN_06042e00(0x060A7258, filename);
        FUN_06042e00(0x060A7268);
        FUN_06042e04();
    }

    fid = FUN_060b4814(filename);
    handle = FUN_060b48c4(fid);
    *(u32 *)(slot + 12) = handle;
    if (handle == 0) {
        FUN_06006e04(0x060A7278, filename);
    }

    *(u32 *)(slot + 4) = 0;
    offset = idx << 13;
    if (offset < 0) {
        offset += 3;
    }
    offset = (offset >> 2) << 2;
    buf = *(u32 *)0x06057AF8 + (u32)offset;
    *(u32 *)(slot + 8) = buf;

    FUN_06055fbc(buf, 0, 8192);
    *(u32 *)(slot + 0) = 0;
    FUN_060b5140(*(u32 *)(slot + 12), 3);
    FUN_060b51fa(*(u32 *)(slot + 12), 4);
    *(u16 *)(slot + 18) = 0;

    return slot;
}
