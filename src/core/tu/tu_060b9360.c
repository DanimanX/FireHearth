/* Translation unit tu_060b9360 (0x060B9360..0x060B99D4) */
#include "sh2.h"

/* The pool word loaded by `mov.w 0x060B99C4,r0` is 0xFE16; `mov.w` sign
 * extends it, so the byte address really is 0xFFFFFE16 — the SH7604 on-chip
 * FRT timer control register (TCR, internal I/O at 0xFFFFFE00..). */
#define FRT_TCR (*(volatile u8 *)0xFFFFFE16)

#define G_060C47E4 (*(volatile u32 *)0x060C47E4)
#define G_060C47E8 (*(volatile u16 *)0x060C47E8)

extern void FUN_060bfa78(u32 a, u32 b, s32 c);
extern void FUN_060bf980(u32 *a, u32 *b, u32 *c, u32 *d, u32 *e);
extern void FUN_060b9b12(u8 **handle, s32 *cur_time, s32 *time_scale);
extern void FUN_060ba0da(u8 **handle, s32 *cur_time, s32 *time_scale);
extern void FUN_060b8152(u8 **handle, u32 size);
extern void FUN_060b80c8(u8 **handle, void *addr, u32 size);
extern s32 FUN_060bf0a8(void *src, s32 a1, s32 a2, void *a3,
                        s32 a4, s32 a5, void *a6, s32 a7, s32 a8);
extern void FUN_060b7c68(s32 err);
extern void FUN_060b8198(u8 **handle);
extern s32 FUN_060b8664(u8 **handle);
extern void FUN_060b8326(u8 **handle);
extern void FUN_060b82b6(u8 **handle);
extern void FUN_060b8be4(u8 *sub, s32 cur_time);
extern s32 FUN_060b89e0(u8 **handle, u32 next_handle);
extern void FUN_060bf7d8(u8 **handle);
extern s32 FUN_060b8f1a(u8 **handle);
extern void FUN_060b886e(u8 **handle);

/* ROM 0x060B9360 */
// @func 0x060B9360 DECOMPILED
void FUN_060b9360(u32 *param_1)
{
    u8 *ctx;
    u8 *sub;
    u8 *hdr;
    s32 result;
    u32 local_0;
    u32 local_4;
    u32 local_8;
    u32 local_c;
    u32 multiplier;

    ctx = (u8 *)(*param_1);
    hdr = *(u8 **)(ctx + 320);
    sub = ctx + 52;
    if (*(s32 *)(sub + 108) == 0)
        return;
    if (*(s32 *)(sub + 132) != 0)
        return;

    if (*(u8 *)(hdr + 38) != 8)
        multiplier = 1;
    else
        multiplier = 2;

    result = (s32)(((*(u32 *)(sub + 124) * multiplier) / 15u) & ~3u);

    FUN_060bf980(param_1, &local_0, &local_8, &local_4, &local_c);

    if (local_c < (u32)result)
        return;

    *(s32 *)(sub + 132) = 1;

    if ((u32)result <= local_4) {
        if (*(u8 *)(hdr + 37) != 1) {
            FUN_060bfa78(local_8, 0, result >> 1);
        }
        FUN_060bfa78(local_0, 0, result >> 1);
    } else {
        if (*(u8 *)(hdr + 37) != 1) {
            FUN_060bfa78(local_8, 0, local_4 >> 1);
        }
        FUN_060bfa78(local_0, 0, local_4 >> 1);

        local_0 = *(u32 *)(ctx + 32);
        result -= local_4;
        local_8 = ((*(u32 *)(sub + 112) >> 1) << 1) + *(u32 *)(ctx + 32);

        if (*(u8 *)(hdr + 37) != 1) {
            FUN_060bfa78(local_8, 0, result >> 1);
        }
        FUN_060bfa78(local_0, 0, result >> 1);
    }
}

/* ROM 0x060B948E */
// @func 0x060B948E DECOMPILED
/* Validates the next entry of a walker described by the object reached through
 * r4.  Register flow:
 *   r5 = *(u32 *)r4            (the walker structure)
 *   mov.w 0x060B94B2 (16-bit) = 0x0140 -> r0; `mov.l @(r0,r5),r7` = the table
 *     base at +320, r4 becomes r5 + 52 (the sub-structure the rest uses)
 *   `mov #64,r0` / `mov.l @(r0,r4),r0` = dword at +116; non-zero -> return 0
 *   r6 = *(u32 *)(r4 + 12); r3 = *(u32 *)(r7 + 60); r6 += 1;
 *     r6 >= r3 -> return 0 (`cmp/hs` + `bf`)
 *   entry = r7 + 64 + r6 * 16 (`shll2` twice), giving r2, r6 and r1 = the
 *     entry's three dwords; r7 = *(u32 *)(r4 + 20) + r2 (delay slot `add r2,r7`)
 *   pool[0x060B954C] = 0x80000000 tests r1: bit set -> return 0 (`bt/s` loads
 *     r5 = 1 when the bit is clear, `bra` loads r5 = 0 when it is set, and
 *     `tst r5,r5` returns 0 for the set case)
 *   r1 == -1 -> return 0 (`cmp/eq #-1`)
 *   r7 += r6; r7 > *(u32 *)(r4 + 72) -> return 0, else 1
 * r0 is set on all four exits, so the result is a 32-bit int. */
u32 FUN_060b948e(u32 obj)
{
    u8 *p;
    u8 *sub;
    u8 *base;
    u32 n;
    u32 a;
    u32 c;
    u32 sum;
    u32 *e;

    p = *(u8 **)obj;
    base = *(u8 **)(p + 320);
    sub = p + 52;

    if (*(s32 *)(sub + 64) != 0)
        return 0;

    n = *(u32 *)(sub + 12) + 1;
    if (n >= *(u32 *)(base + 60))
        return 0;

    e = (u32 *)(base + 64 + n * 16);
    a = e[0];
    c = e[2];

    sum = *(u32 *)(sub + 20) + a;
    if ((s32)c == -1 || (c & 0x80000000u) != 0u)
        return 0;

    sum += e[1];
    if (sum > *(u32 *)(sub + 72))
        return 0;

    return 1;
}

/* ROM 0x060B94FE */
// @func 0x060B94FE DECOMPILED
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

    if (ts + dur < cur_time && FUN_060b948e((u32)handle) != 0) {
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

/* ROM 0x060B996C */
// @func 0x060B996C DECOMPILED
/* Read-modify-writes the low two bits of TCR to 2 (clock select), then clears
 * the two state cells. The `rts` carries the last halfword store. */
void FUN_060b996c(void)
{
    FRT_TCR = (FRT_TCR & ~3) | 2;
    G_060C47E4 = 0;
    G_060C47E8 = 0;
}

/* ROM 0x060B998C */
// @func 0x060B998C DECOMPILED
/* Reads the two bytes at 0x0000FE12 / 0x0000FE13 (the `mov.w` pool words at
 * 0x060B99C6 / 0x060B99C8 are those *addresses*: 0xFE12 and 0xFE13) and
 * combines them big-endian into a 16-bit tick counter.
 *
 * When the new value is lower than the last one stored at 0x060C47E8 the
 * 32-bit accumulator at 0x060C47E4 is advanced by 0x100 (`mov.w` pool at
 * 0x060B99CA), the counter is latched, and the high byte of the tick plus the
 * accumulator is returned. */
u32 FUN_060b998c(void)
{
    u16 v;
    u32 hi;

    v = (u16)((*(volatile u8 *)0xFFFFFE12 << 8) | *(volatile u8 *)0xFFFFFE13);

    if (v < *(vu16 *)0x060C47E8)
        *(vu32 *)0x060C47E4 += 0x100;

    *(vu16 *)0x060C47E8 = v;

    hi = v;
    hi >>= 8;
    hi &= 255;
    return hi + *(vu32 *)0x060C47E4;
}

/* Full Cinepak task step 0x060B9760 (CPK_Task): parses stream header,
 * dispatches audio/video sample decoding, paces display timing, and handles
 * seamless next-movie chaining / end-of-stream cleanup. */
void FUN_060b9760(u8 **handle)
{
    u8 *ctx = *handle;
    u8 *sub = ctx + 52;
    u8 *hdr = *(u8 **)(ctx + 0x140);
    volatile u32 *next_slot = (volatile u32 *)0x060C47D8;
    s32 state;
    s32 cur_time;
    s32 ts;

    (*(volatile u32 *)(sub + 0xF8))++;
    FUN_060b8198(handle);

    state = *(volatile s32 *)(sub + 4);
    if (state <= 1 || state >= 5)
        return;

    if (state == 2) {
        if (FUN_060b8664(handle) != 0)
            return;
        hdr = *(u8 **)(ctx + 0x140);
    }

    if (*(volatile u32 *)(sub + 56) != 0 &&
        *(volatile u32 *)(sub + 24) != 0 &&
        *(volatile u32 *)(sub + 8) == 0) {
        FUN_060b8326(handle);
        *(volatile u32 *)(sub + 56) = 0;
        return;
    }

    if (*(volatile u32 *)(sub + 12) >= *(volatile u32 *)(hdr + 60)) {
        FUN_060b82b6(handle);
        FUN_060b9360((u32 *)handle);
        if (*(volatile u32 *)(sub + 32) != 0) {
            FUN_060b9b12(handle, &cur_time, &ts);
            if (*(volatile s32 *)(sub + 36) > cur_time) {
                (*(volatile u32 *)(sub + 0xFC))++;
                return;
            }
            FUN_060b8be4(sub, cur_time);
            return;
        }
        FUN_060b82b6(handle);
        if (*next_slot == 0) {
            if (*(volatile u32 *)(sub + 44) != 0) {
                FUN_060ba0da(handle, &cur_time, &ts);
                if (ts < *(volatile s32 *)(sub + 0x88))
                    return;
            } else {
                FUN_060b9b12(handle, &cur_time, &ts);
                if (cur_time < *(volatile s32 *)(sub + 0xE8))
                    return;
            }
        }
        if (*next_slot == 0 || FUN_060b89e0(handle, *next_slot) != 0) {
            FUN_060bf7d8(handle);
        }
        *(volatile s32 *)(sub + 4) = 5;
        *next_slot = 0;
        return;
    }

    {
        u32 idx = *(volatile u32 *)(sub + 12);
        u8 *ent = hdr + 64 + (idx << 4);
        if (*(volatile s32 *)(ent + 8) == -1) {
            if (FUN_060b8f1a(handle) == 0) {
                (*(volatile u32 *)(sub + 12))++;
            }
        }
    }

    {
        u32 idx = *(volatile u32 *)(sub + 12);
        if (idx < *(volatile u32 *)(hdr + 60)) {
            u8 *ent = hdr + 64 + (idx << 4);
            if (*(volatile s32 *)(ent + 8) != -1) {
                if (FUN_060b94fe(handle) == 0) {
                    (*(volatile u32 *)(sub + 12))++;
                }
            }
        }
    }

    if (*(volatile u32 *)(sub + 12) == *(volatile u32 *)(hdr + 60)) {
        FUN_060b82b6(handle);
        FUN_060b9360((u32 *)handle);
    }

    if (*(volatile u32 *)(sub + 32) != 0) {
        FUN_060b9b12(handle, &cur_time, &ts);
        if (*(volatile s32 *)(sub + 36) > cur_time) {
            (*(volatile u32 *)(sub + 0xFC))++;
        } else {
            FUN_060b8be4(sub, cur_time);
        }
    }

    if (*(volatile s32 *)(sub + 4) == 3 && *(volatile u32 *)(sub + 12) > 0) {
        FUN_060b82b6(handle);
        FUN_060b886e(handle);
    }
}
