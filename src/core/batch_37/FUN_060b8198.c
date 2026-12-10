/* ROM 0x060B8198 */
// @func 0x060B8198 DECOMPILED
#include "sh2.h"

extern s32  FUN_060bdb64(void);
extern void FUN_060b7c68(s32 code);
extern void FUN_060bfa18(u8 **handle, u32 arg1);
extern void FUN_060b811c(u8 **handle, u32 arg1);
extern void FUN_060bdadc(u32 arg0, u32 arg1, u32 arg2);

/* Advances an active DMA/audio transfer queue on stream `*handle`, checking
 * completion via FUN_060bdb64, replicating the boundary sample for ring
 * wraparound when needed, and either finalizing the transfer (when the queue
 * index at sub+172 reaches 0) or launching the next queued entry via
 * FUN_060bdadc. */
void FUN_060b8198(u8 **handle)
{
    u8 *obj;
    u8 *sub;
    u8 *hdr;
    s32 status;
    s8 idx;
    s8 off;
    u8 *dst;
    u8 *end_ptr;
    u32 *entry;

    obj = *handle;
    hdr = *(u8 **)(obj + 320);
    sub = obj + 52;

    if (*(s32 *)(sub + 156) == 0) {
        return;
    }
    if (*(s32 *)(sub + 160) == 0) {
        return;
    }

    status = FUN_060bdb64();
    if (status == 2) {
        return;
    }
    if (status == 1) {
        FUN_060b7c68(2050);
    }

    idx = (s8)(*(s32 *)(sub + 172));
    off = (s8)((idx << 2) + (idx << 3));
    dst = *(u8 **)(sub + 176 + (s32)off);
    end_ptr = dst + *(u32 *)(sub + 112);

    if (dst == *(u8 **)(obj + 32) || dst == *(u8 **)(sub + 116)) {
        if (*(u8 *)(hdr + 38) == 16) {
            *(u16 *)(end_ptr - 2) = *(u16 *)dst;
        } else {
            *(u8 *)(end_ptr - 1) = *(u8 *)dst;
        }
    }

    if (*(s32 *)(sub + 172) == 0) {
        FUN_060bfa18(handle, *(u32 *)(sub + 164));
        FUN_060b811c(handle, *(u32 *)(sub + 168));
        *(u32 *)(sub + 164) = 0;
        *(u32 *)(sub + 168) = 0;
        *(u32 *)(sub + 160) = 0;
        *(volatile u32 *)0x060C47DC = 0;
        return;
    }

    *(s32 *)(sub + 172) -= 1;
    idx = (s8)(*(s32 *)(sub + 172));
    off = (s8)((idx << 2) + (idx << 3));
    entry = (u32 *)(sub + 176 + (s32)off);
    FUN_060bdadc(entry[0], entry[1], entry[2]);
}
