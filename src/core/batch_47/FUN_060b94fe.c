/* ROM 0x060B94FE */
// @func 0x060B94FE DECOMPILED
#include "sh2.h"

extern void FUN_060b9b12(u8 **handle, s32 *cur_time, s32 *time_scale);
extern s32 FUN_060b948e(u8 **handle);
extern void FUN_060b8152(u8 **handle, u32 size);
extern void FUN_060b80c8(u8 **handle, void *addr, u32 size);
extern s32 FUN_060bf0a8(void *src, s32 a1, s32 a2, void *a3,
                        s32 a4, s32 a5, void *a6, s32 a7, s32 a8);
extern void FUN_060b7c68(s32 err);
extern void FUN_060b8198(u8 **handle);

/* Decodes the next video frame from the stream ring buffer (skipping late frames if permitted). */
s32 FUN_060b94fe(u8 **handle)
{
    u8 *ctx;
    u8 *sub;
    u8 *hdr;
    u8 *ent;
    u32 pos;
    u32 ring_size;
    s32 diff;
    s32 ring_addr;
    u32 size;
    u32 raw_ts;
    s32 ts;
    s32 dur;
    s32 is_keyframe;
    s32 cur_time;
    s32 time_scale;
    s32 err;

    ctx = *handle;
    sub = ctx + 52;
    hdr = *(u8 **)(ctx + 320);

    if (*(volatile s32 *)(sub + 8) == 1) {
        (*(volatile s32 *)(sub + 252))++;
        return -1;
    }

    if (*(volatile s32 *)(sub + 32) != 0) {
        (*(volatile s32 *)(sub + 252))++;
        return -1;
    }

    ent = hdr + 64 + (*(volatile s32 *)(sub + 12) << 4);
    pos = *(volatile u32 *)(sub + 20) + *(volatile u32 *)(ent + 0);
    ring_size = *(volatile u32 *)(sub + 100);
    if (pos < ring_size) {
        ring_addr = (s32)pos - *(volatile s32 *)(sub + 96) + *(volatile s32 *)(sub + 88);
    } else {
        diff = (s32)pos - *(volatile s32 *)(sub + 96);
        if (diff >= 0) {
            ring_addr = (s32)((u32)diff % ring_size) + *(volatile s32 *)(sub + 88);
        } else {
            ring_addr = -(s32)((u32)(-diff) % ring_size) + *(volatile s32 *)(sub + 88);
        }
    }

    size = *(volatile u32 *)(ent + 4);
    raw_ts = *(volatile u32 *)(ent + 8);
    dur = *(volatile s32 *)(ent + 12);
    is_keyframe = ((raw_ts & 0x80000000u) != 0u) ? 0 : 1;
    ts = (s32)(raw_ts & 0x7FFFFFFFu);

    if (pos + size > *(volatile u32 *)(sub + 72)) {
        (*(volatile s32 *)(sub + 256))++;
        return -1;
    }

    FUN_060b9b12(handle, &cur_time, &time_scale);

    if (*(volatile s32 *)(sub + 60) != 0 && ts > cur_time) {
        (*(volatile s32 *)(sub + 252))++;
        return -1;
    }

    if (ts + dur < cur_time && FUN_060b948e(handle) != 0) {
        FUN_060b8152(handle, size);
        (*(volatile s32 *)(sub + 240))++;
        (*(volatile s32 *)(sub + 16))++;
        (*(volatile s32 *)(sub + 12))++;

        ent = hdr + 64 + (*(volatile s32 *)(sub + 12) << 4);
        pos = *(volatile u32 *)(sub + 20) + *(volatile u32 *)(ent + 0);
        ring_size = *(volatile u32 *)(sub + 100);
        if (pos < ring_size) {
            ring_addr = (s32)pos - *(volatile s32 *)(sub + 96) + *(volatile s32 *)(sub + 88);
        } else {
            diff = (s32)pos - *(volatile s32 *)(sub + 96);
            if (diff >= 0) {
                ring_addr = (s32)((u32)diff % ring_size) + *(volatile s32 *)(sub + 88);
            } else {
                ring_addr = -(s32)((u32)(-diff) % ring_size) + *(volatile s32 *)(sub + 88);
            }
        }

        size = *(volatile u32 *)(ent + 4);
        raw_ts = *(volatile u32 *)(ent + 8);
        dur = *(volatile s32 *)(ent + 12);
        is_keyframe = ((raw_ts & 0x80000000u) != 0u) ? 0 : 1;
        ts = (s32)(raw_ts & 0x7FFFFFFFu);
    }

    FUN_060b80c8(handle, (void *)ring_addr, size);

    err = FUN_060bf0a8(
        (void *)ring_addr,
        *(volatile s32 *)(ctx + 12),
        *(volatile s32 *)(ctx + 16),
        (void *)(ctx + 4496),
        (s32)(*(volatile s8 *)(hdr + 36)),
        *(volatile s32 *)(sub + 52),
        (void *)(ctx + 384),
        *(volatile s32 *)(hdr + 44),
        *(volatile s32 *)(sub + 68)
    );
    if (err != 0) {
        FUN_060b7c68(err);
    }

    *(volatile s32 *)(sub + 32) = 1;
    *(volatile s32 *)(sub + 28) = is_keyframe;
    *(volatile s32 *)(sub + 36) = ts;
    *(volatile s32 *)(sub + 40) = dur;

    FUN_060b8198(handle);
    FUN_060b8152(handle, size);
    (*(volatile s32 *)(sub + 16))++;

    return 0;
}
