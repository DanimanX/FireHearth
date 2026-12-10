/* ROM 0x060B3C0C */
// @func 0x060B3C0C DECOMPILED
#include "sh2.h"

extern void FUN_060b8010(u8 **handle, u32 *out_buf, s32 *out_avail, s32 *out_extra);
extern s32  FUN_060b4d90(u32 stm, s32 sectors, u32 buf, s32 bytes);
extern void FUN_060b7c68(s32 code);
extern s32  FUN_060b4ffe(u32 stm);
extern void FUN_060b4f6c(u32 stm, s32 *out_status, s32 *out_done);
extern void FUN_060b8088(u8 **handle, s32 delta);

/* Drives sector-aligned (2048-byte) stream reads for `*handle`. When idle
 * (obj+336 == 0), queries free ring space via FUN_060b8010 and starts a read
 * via FUN_060b4d90; when active, polls completion via FUN_060b4ffe /
 * FUN_060b4f6c and advances the ring write pointer via FUN_060b8088. */
void FUN_060b3c0c(u8 **handle)
{
    u8 *obj;
    s32 done_bytes;
    s32 avail_bytes;
    u32 buf_ptr;
    s32 out_status;
    s32 out_extra;
    s32 max_bytes;
    s32 req_bytes;
    s32 sectors;
    s32 xfer_bytes;
    s32 st;
    s32 delta;

    obj = *handle;
    if (*(s32 *)(obj + 348) >= *(s32 *)(obj + 352)) {
        return;
    }

    if (*(s32 *)(obj + 336) == 0) {
        FUN_060b8010(handle, &buf_ptr, &avail_bytes, &out_extra);
        if (avail_bytes < 2048) {
            return;
        }

        max_bytes = (*(s32 *)((*handle) + 332)) << 11;
        if (avail_bytes >= max_bytes) {
            req_bytes = max_bytes;
        } else {
            req_bytes = avail_bytes;
        }

        sectors = req_bytes / 2048;
        xfer_bytes = sectors << 11;

        if (FUN_060b4d90(*(u32 *)((*handle) + 328), sectors, buf_ptr, xfer_bytes) < 0) {
            FUN_060b7c68(2305);
            return;
        }

        obj = *handle;
        *(s32 *)(obj + 340) = xfer_bytes;
        *(s32 *)(obj + 336) = 1;
        *(s32 *)(obj + 344) = 0;
        return;
    }

    st = FUN_060b4ffe(*(u32 *)(obj + 328));
    if (st < 0) {
        FUN_060b7c68(2305);
        return;
    }

    FUN_060b4f6c(*(u32 *)((*handle) + 328), &out_status, &done_bytes);
    if (done_bytes > 0) {
        obj = *handle;
        delta = done_bytes - *(s32 *)(obj + 344);
        *(s32 *)(obj + 344) = done_bytes;
        if (delta > 0) {
            FUN_060b8088(handle, delta);
        }
    }

    if (done_bytes >= *(s32 *)((*handle) + 340) || st == 0) {
        *(s32 *)((*handle) + 336) = 0;
    }
}
