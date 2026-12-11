/* ROM 0x060B3C0C */
// @func 0x060B3C0C DECOMPILED
#include "sh2.h"

extern void FUN_060b8010(u8 **handle, u32 *out_buf, s32 *out_avail, s32 *out_extra);
extern s32  FUN_060b4d90(u32 stm, s32 sectors, u32 buf, s32 bytes);
extern void FUN_060b7c68(s32 code);
extern s32  FUN_060b4ffe(u32 stm);
extern void FUN_060b4f6c(u32 stm, s32 *out_status, s32 *out_done);
extern void FUN_060b8088(u8 **handle, s32 delta);

typedef struct {
    u8 pad[328];
    u32 stm;          /* +328 (0x148) */
    s32 max_sectors;  /* +332 (0x14c) */
    s32 active;       /* +336 (0x150) */
    s32 xfer_bytes;   /* +340 (0x154) */
    s32 done_bytes;   /* +344 (0x158) */
    s32 cur_pos;      /* +348 (0x15c) */
    s32 total_size;   /* +352 (0x160) */
} StreamObj;

/* Drives sector-aligned (2048-byte) stream reads for `*handle`. When idle
 * (active == 0), queries free ring space via FUN_060b8010 and starts a read
 * via FUN_060b4d90; when active, polls completion via FUN_060b4ffe /
 * FUN_060b4f6c and advances the ring write pointer via FUN_060b8088. */
void FUN_060b3c0c(StreamObj **handle)
{
    s32 done_bytes;
    s32 avail_bytes;
    u32 buf_ptr;
    s32 out_status;
    s32 out_extra;
    s32 sectors;
    s32 xfer_bytes;
    s32 st;
    s32 delta;

    if ((*handle)->cur_pos >= (*handle)->total_size) {
        return;
    }

    if ((*handle)->active == 0) {
        FUN_060b8010((u8 **)handle, &buf_ptr, &avail_bytes, &out_extra);
        if (avail_bytes < 2048) {
            return;
        }

        if (avail_bytes >= ((*handle)->max_sectors << 11)) {
            sectors = ((*handle)->max_sectors << 11) / 2048;
        } else {
            sectors = avail_bytes / 2048;
        }
        xfer_bytes = sectors << 11;

        if (FUN_060b4d90((*handle)->stm, sectors, buf_ptr, xfer_bytes) < 0) {
            FUN_060b7c68(2305);
            return;
        }

        (*handle)->xfer_bytes = xfer_bytes;
        (*handle)->active = 1;
        (*handle)->done_bytes = 0;
        return;
    }

    st = FUN_060b4ffe((*handle)->stm);
    if (st < 0) {
        FUN_060b7c68(2305);
        return;
    }

    FUN_060b4f6c((*handle)->stm, &out_status, &done_bytes);
    if (done_bytes > 0) {
        delta = done_bytes - (*handle)->done_bytes;
        (*handle)->done_bytes = done_bytes;
        if (delta > 0) {
            FUN_060b8088((u8 **)handle, delta);
        }
    }

    if (done_bytes >= (*handle)->xfer_bytes || st == 0) {
        (*handle)->active = 0;
    }
}
