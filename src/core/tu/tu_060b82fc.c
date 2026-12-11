/* Translation unit tu_060b82fc (0x060B82FC..0x060B8586) */
#include "sh2.h"

extern void FUN_060b82b6(u32 *handle);
extern void FUN_060bf7d8(u32 *handle);
extern u32 FUN_060b9a62(u32 *handle);
extern void FUN_060bf8ec(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);

#define G_060C4754 (*(u32 *)0x060C4754)

typedef struct {
    u8 pad0[37];
    u8 channels; /* +37 */
    u8 bits;     /* +38 */
} StreamFmt;

typedef struct {
    u32 pad0;
    u32 state;      /* +4 */
    u8  pad8[84];
    u32 f5c;        /* +92 */
    u8  pad60[8];
    u32 f68;        /* +104 */
    u32 f6c;        /* +108 */
    u32 buf_size;   /* +112 */
    u32 f74;        /* +116 */
    u32 write_ptr;  /* +120 */
    u8  pad7c[12];
    u32 f88;        /* +0x88 (136) */
    u32 pad8c;
    u32 f90;        /* +0x90 (144) */
    u8  pad94[80];
    u32 timestamp;  /* +0xE4 (228) */
} StreamSub;

typedef struct {
    u8         pad0[32];
    u32        buf_base; /* +32 */
    u8         pad24[16];
    StreamSub  sub;      /* +52 */
    u8         pad_after[0x140 - 52 - sizeof(StreamSub)];
    StreamFmt *fmt;      /* +0x140 */
} StreamBase;

/* ROM 0x060B82FC */
// @func 0x060B82FC DECOMPILED
/* Flushes the queue and advances the state word at (*handle)+0x38 from 4 to 5.
 * The base (*handle) is read once, before the call, so the store at the end
 * uses the value captured on entry (add #52,r13 with r13 = *handle). */
void FUN_060b82fc(u32 *handle)
{
    StreamSub *sub = (StreamSub *)(*handle + 52);

    FUN_060b82b6(handle);
    if (sub->state == 4)
        FUN_060bf7d8(handle);
    sub->state = 5;
}

/* ROM 0x060B8326 */
// @func 0x060B8326 DECOMPILED
/* Updates PCM stream playback state for handle: records the timestamp from
 * 0x060C4754, advances the consumed sample counter, computes the wrapped ring
 * buffer offset, transfers mono or stereo channels via FUN_060bf8ec, and sets
 * the active flag at offset +56. */
void FUN_060b8326(u32 *handle)
{
    StreamBase *base;
    StreamSub *sub;
    StreamFmt *fmt;
    u32 diff;
    u32 byte_diff;
    s32 offset;
    u32 aligned;

    base = (StreamBase *)*handle;
    fmt = base->fmt;
    sub = &base->sub;

    FUN_060b82b6(handle);
    sub->timestamp = G_060C4754;

    if (sub->f6c != 0UL) {
        FUN_060bf7d8(handle);
        sub->f90 += FUN_060b9a62(handle);

        diff = sub->f88 - sub->f90;
        if (fmt->bits == 8U) {
            byte_diff = diff;
        } else {
            byte_diff = diff << 1;
        }

        offset = (s32)(((sub->write_ptr - byte_diff) - base->buf_base + (sub->buf_size << 8)) % sub->buf_size);

        aligned = sub->f68 & ~3UL;
        if (fmt->channels == 1U) {
            FUN_060bf8ec(
                sub->f5c,
                aligned,
                base->buf_base,
                sub->buf_size,
                (u32)offset
            );
        } else {
            FUN_060bf8ec(
                sub->f5c,
                aligned,
                base->buf_base,
                sub->buf_size,
                (u32)offset
            );
            FUN_060bf8ec(
                sub->f5c,
                aligned,
                sub->f74,
                sub->buf_size,
                (u32)offset
            );
        }

        sub->write_ptr -= (u32)((offset >> 1) << 1);
        if (sub->write_ptr < base->buf_base) {
            sub->write_ptr += (sub->buf_size >> 1) << 1;
        }
    }

    sub->state = 1UL;
}
