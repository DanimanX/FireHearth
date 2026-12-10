/* Translation unit tu_060b8010 (0x060B8010..0x060B811C, 268 bytes)
 *
 * Ring-buffer window query, advance, and wrap-copy routines (Cinepak / MPG
 * stream ring buffer).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060b8010 (110B): DECOMPILED (PARTIAL 76% of 54 insns)
 *   - FUN_060b8088  (64B): DECOMPILED (PARTIAL 74% of 31 insns)
 *   - FUN_060b80c8  (78B): DECOMPILED (PARTIAL 58% of 39 insns)
 */
#include "sh2.h"

extern void FUN_060bfaa4(u32 dst, u32 src, u32 count);

typedef struct {
    u32 pad0;           /* +0x00 (0) */
    s32 mode;           /* +0x04 (4) */
    u32 pad1[16];       /* +0x08..+0x47 (8..71) */
    s32 read_pos;       /* +0x48 (72) */
    s32 write_pos;      /* +0x4C (76) */
    u32 ptr;            /* +0x50 (80) */
    u32 wrap_thresh;    /* +0x54 (84) */
    u32 buf_base;       /* +0x58 (88) */
    u32 buf_end;        /* +0x5C (92) */
    u32 pad2;           /* +0x60 (96) */
    u32 buf_size;       /* +0x64 (100) */
} RingBuf;

typedef struct {
    u8 pad[52];
    RingBuf ring;
} RingOwner;

typedef struct {
    RingOwner *owner;
} RingHandle;

/* ROM 0x060B8010 */
// @func 0x060B8010 DECOMPILED
void FUN_060b8010(RingHandle *h, u32 *out_ptr, s32 *out_len, s32 *out_total)
{
    RingBuf *r = &h->owner->ring;
    s32 avail;

    if (r->ptr >= r->buf_end && r->mode >= 3) {
        r->ptr -= r->buf_size;
    }
    avail = (s32)r->buf_size + r->write_pos - r->read_pos;
    *out_total = avail;
    if (avail <= 0) {
        *out_len = 0;
        *out_ptr = 0;
    } else {
        if (r->ptr >= r->wrap_thresh) {
            *out_len = (s32)(r->buf_end - r->ptr);
        } else {
            *out_len = *out_total;
        }
        *out_ptr = r->ptr;
    }
}

/* ROM 0x060B8088 */
// @func 0x060B8088 DECOMPILED
void FUN_060b8088(RingHandle *h, u32 delta)
{
    RingBuf *r = &h->owner->ring;

    r->read_pos += (s32)delta;
    r->ptr += delta;
    if (r->ptr >= r->buf_end && r->mode >= 3) {
        r->ptr -= r->buf_size;
    }
}

/* ROM 0x060B80C8 */
// @func 0x060B80C8 DECOMPILED
void FUN_060b80c8(RingHandle *h, u32 addr, u32 len)
{
    RingBuf *r = &h->owner->ring;

    if (addr + len > r->buf_end) {
        u32 end = r->buf_end;
        FUN_060bfaa4(end, r->buf_base, ((addr + len) - end + 3) >> 2);
    }
}
