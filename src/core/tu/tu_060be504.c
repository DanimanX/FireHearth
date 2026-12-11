/* Translation unit tu_060be504 (0x060BE504..0x060BF410) */
#include "sh2.h"

extern u32 FUN_06055958(u32 param_1, u32 param_2);
extern void FUN_06055f78(void *dst, const void *src, u32 len);
extern u8 *FUN_060b8bae(u32 index);
extern void FUN_060b99d4(u32 *slot, u8 *obj52);

/* @func 0x060BE504 DECOMPILED */
/* Clears and initialises two register tables.
 *
 * First 32 halfword slots at 0x060C4804: slot i = 0, slot 32+i = i, slot
 * 64+i = 31 (the last one is the zext.w of the `mov #31,r12` constant).
 * Then 0x0100 words at 0x060C48C4 (the count is the word literal at
 * 0x060BE5AE): word i = 0, word 256+i = i, word 512+i = 255 (literal at
 * 0x060BE5AA).  The loop counters are compared with cmp/hs (unsigned), r13
 * holds the 512 offset and the third store sits in the bf/s delay slot, so it
 * also runs on the final pass. */
void FUN_060be504(void)
{
    u16 *t1 = (u16 *)0x060C4804;
    u32 *t2 = (u32 *)0x060C48C4;
    u32 i;

    for (i = 0; i < 32; i++) {
        t1[i] = 0;
        t1[i + 32] = (u16)i;
        t1[i + 64] = 31;
    }

    for (i = 0; i < 256; i++) {
        t2[i] = 0;
        t2[i + 256] = i;
        t2[i + 512] = 255;
    }
}

/* @func 0x060BE562 DECOMPILED */
void FUN_060be562(u8 *src, u8 *dst)
{
    u32 packed_header;
    u32 high_word;
    u32 low_word;
    const u32 *table_base;
    s32 alloc_result;
    s32 loop_counter;
    u32 pixel_byte;
    u32 shift_amount;
    u32 doubled_shift;
    u32 half_shift;
    u32 index_a;
    u32 index_b;
    u32 index_c;
    u32 color_value;
    u32 temp_a;
    u32 temp_b;

    table_base = (const u32 *)0x060C4CC4;

    high_word = (u32)(*(u16 *)src);
    low_word = (u32)(*(u16 *)(src + 2));

    high_word = (high_word << 16) & 0xFFFF0000U;
    low_word = low_word & 0x0000FFFFU;
    packed_header = (high_word | low_word) & 0x00FFFFFFU;

    alloc_result = (s32)FUN_06055958(packed_header - 4, 6);

    if (alloc_result <= 0) {
        return;
    }

    pixel_byte = (u32)(*src) & 0xFF;

    if (pixel_byte == 32) {
        goto func_exit;
    }

    loop_counter = alloc_result;

    if (loop_counter == 0) {
        goto func_exit;
    }

    /* 4-pixel-per-entry loop */
    do {
        shift_amount = (u32)(*(u8 *)(src + 5));
        shift_amount = shift_amount << 1;
        doubled_shift = (u32)(*(u8 *)(src + 4));
        half_shift = doubled_shift;
        doubled_shift = doubled_shift + shift_amount;
        half_shift = half_shift + half_shift;
        half_shift = half_shift >> 1;

        /* pixel 0 */
        pixel_byte = (u32)(*src) & 0xFF;
        src += 1;

        index_a = doubled_shift + pixel_byte;
        color_value = table_base[index_a] << 16;

        index_b = pixel_byte - half_shift;
        temp_a = table_base[index_b] << 8;
        color_value |= temp_a;

        index_c = shift_amount + pixel_byte;
        temp_b = table_base[index_c];
        color_value |= temp_b | 0x80000000U;

        *(u32 *)dst = color_value;
        dst += 4;

        /* pixel 1 */
        pixel_byte = (u32)(*src) & 0xFF;
        src += 1;

        index_a = doubled_shift + pixel_byte;
        color_value = table_base[index_a] << 16;

        index_b = pixel_byte - half_shift;
        temp_a = table_base[index_b] << 8;
        color_value |= temp_a;

        index_c = shift_amount + pixel_byte;
        temp_b = table_base[index_c];
        color_value |= temp_b | 0x80000000U;

        *(u32 *)dst = color_value;
        dst += 4;

        /* pixel 2 */
        pixel_byte = (u32)(*src) & 0xFF;
        src += 1;

        index_a = doubled_shift + pixel_byte;
        color_value = table_base[index_a] << 16;

        index_b = pixel_byte - half_shift;
        temp_a = table_base[index_b] << 8;
        color_value |= temp_a;

        index_c = shift_amount + pixel_byte;
        temp_b = table_base[index_c];
        color_value |= temp_b | 0x80000000U;

        *(u32 *)dst = color_value;
        dst += 4;

        /* pixel 3 */
        pixel_byte = (u32)(*src) & 0xFF;

        index_a = doubled_shift + pixel_byte;
        color_value = table_base[index_a] << 16;

        index_b = pixel_byte - half_shift;
        temp_a = table_base[index_b] << 8;
        color_value |= temp_a;

        index_c = shift_amount + pixel_byte;
        temp_b = table_base[index_c];
        color_value |= temp_b | 0x80000000U;

        *(u32 *)dst = color_value;

        loop_counter = loop_counter - 1;
        dst += 4;
        src += 3;

    } while (loop_counter > 0);

func_exit:
    return;
}

/* @func 0x060BEB64 DECOMPILED */
/* Processes an array of packed 16-bit values, computing weighted differences
   and clamping results. */
void FUN_060beb64(u32 packed_values, s32 threshold, u32 *output_array)
{
    u32 high_byte = (packed_values >> 16) & 0xFF;
    u32 mid_byte = (packed_values >> 8) & 0xFF;
    u32 low_byte = packed_values & 0xFF;
    u32 i = 1024;

    do {
        u32 current = *output_array;
        s32 cur_high = ((s16)(current >> 16)) & 0xFF;
        s32 cur_mid = ((s32)current >> 8) & 0xFF;
        s32 cur_low = current & 0xFF;
        s32 diff_high = (s32)high_byte - cur_high;
        s32 diff_mid = (s32)mid_byte - cur_mid;
        s32 diff_low = (s32)low_byte - cur_low;
        s32 sum;

        if (diff_high < 0)
            diff_high = cur_high - (s32)high_byte;
        sum = diff_high;

        if (diff_mid < 0)
            diff_mid = cur_mid - (s32)mid_byte;
        sum += diff_mid;

        if (diff_low < 0)
            diff_low = cur_low - (s32)low_byte;
        sum += diff_low;

        if (sum <= threshold) {
            *output_array = current & 0x7FFFFFFF;
        }
        output_array++;
    } while (--i != 0);
}

/* @func 0x060BECD2 DECOMPILED */
void FUN_060becd2(u8 *dst, u32 stride, u32 width, u32 height,
                  const s8 *src, const u32 *const *cb_v4,
                  const u32 *const *cb_v1, s32 has_flags)
{
    u8 *row0;
    u8 *row1;
    u8 *row2;
    u8 *row3;
    u32 row_skip;
    u32 cols;
    u32 rows;
    u32 x;
    u32 y;
    u32 flags;
    s32 bits_left;
    const u32 *p;
    u32 v;

    row0 = dst;
    row1 = row0 + stride;
    row2 = row1 + stride;
    row3 = row2 + stride;

    row_skip = (stride - width) << 2;
    cols = width >> 2;
    rows = height >> 2;

    if (has_flags != 0) {
        bits_left = 0;
        flags = 0;
    } else {
        bits_left = 0x7FFFFFFF;
        flags = 0;
    }

    for (y = rows; y > 0; y--) {
        for (x = cols; x > 0; x--) {
            if (bits_left == 0) {
                flags = ((u32)(u8)src[0] << 24)
                      | ((u32)(u8)src[1] << 16)
                      | ((u32)(u8)src[2] << 8)
                      | (u32)(u8)src[3];
                src += 4;
                bits_left = 32;
            }

            if ((s32)flags < 0) {
                p = cb_v4[*src++];
                ((u32 *)row0)[0] = p[0];
                ((u32 *)row0)[1] = p[1];
                ((u32 *)row1)[0] = p[2];
                ((u32 *)row1)[1] = p[3];

                p = cb_v4[*src++];
                ((u32 *)row0)[2] = p[0];
                ((u32 *)row0)[3] = p[1];
                ((u32 *)row1)[2] = p[2];
                ((u32 *)row1)[3] = p[3];

                p = cb_v4[*src++];
                ((u32 *)row2)[0] = p[0];
                ((u32 *)row2)[1] = p[1];
                ((u32 *)row3)[0] = p[2];
                ((u32 *)row3)[1] = p[3];

                p = cb_v4[*src++];
                ((u32 *)row2)[2] = p[0];
                ((u32 *)row2)[3] = p[1];
                ((u32 *)row3)[2] = p[2];
                ((u32 *)row3)[3] = p[3];
            } else {
                p = cb_v1[*src++];
                v = p[0];
                ((u32 *)row0)[0] = v;
                ((u32 *)row0)[1] = v;
                ((u32 *)row1)[0] = v;
                ((u32 *)row1)[1] = v;

                v = p[1];
                ((u32 *)row0)[2] = v;
                ((u32 *)row0)[3] = v;
                ((u32 *)row1)[2] = v;
                ((u32 *)row1)[3] = v;

                v = p[2];
                ((u32 *)row2)[0] = v;
                ((u32 *)row2)[1] = v;
                ((u32 *)row3)[0] = v;
                ((u32 *)row3)[1] = v;

                v = p[3];
                ((u32 *)row2)[2] = v;
                ((u32 *)row2)[3] = v;
                ((u32 *)row3)[2] = v;
                ((u32 *)row3)[3] = v;
            }

            row0 += 16;
            row1 += 16;
            row2 += 16;
            row3 += 16;

            flags <<= 1;
            bits_left--;
        }

        row0 += row_skip;
        row1 += row_skip;
        row2 += row_skip;
        row3 += row_skip;
    }
}

/* @func 0x060BEEA6 DECOMPILED */
/*
 * Processes a compressed vertex strip.
 *
 * vertexBuffer  - destination buffer for expanded vertex data
 * vertexStride  - byte stride between consecutive vertices in vertexBuffer
 * paletteBase   - base of the palette / attribute lookup table
 * commandStream - compressed command stream
 * vertexCount   - number of vertices in the strip
 * paletteCount  - number of palette entries (pre-shifted by 2)
 *
 * The command stream encodes per-vertex commands in 4-byte groups.
 * Each command byte is consumed from the stream; its value selects
 * a 16-byte block from the palette table that is replicated into
 * four output vertex slots.
 */
void FUN_060beea6(u8 *dst, u32 stride, u32 width, u32 height,
                  const s8 *src, const u32 *const *cb_v4,
                  const u32 *const *cb_v1)
{
    u8 *row0;
    u8 *row1;
    u8 *row2;
    u8 *row3;
    u32 row_skip;
    u32 cols;
    u32 rows;
    u32 x;
    u32 y;
    u32 flags;
    s32 bits_left;
    const u32 *p;
    u32 v;

    row0 = dst;
    row1 = row0 + stride;
    row2 = row1 + stride;
    row3 = row2 + stride;

    row_skip = (stride - width) << 2;
    cols = width >> 2;
    rows = height >> 2;
    bits_left = 0;

    for (y = rows; y > 0; y--) {
        for (x = cols; x > 0; x--) {
            if (bits_left == 0) {
                flags = ((u32)(u8)src[0] << 24)
                      | ((u32)(u8)src[1] << 16)
                      | ((u32)(u8)src[2] << 8)
                      | (u32)(u8)src[3];
                src += 4;
                bits_left = 32;
            }

            if ((s32)flags < 0) {
                flags <<= 1;
                bits_left--;
                if (bits_left == 0) {
                    flags = ((u32)(u8)src[0] << 24)
                          | ((u32)(u8)src[1] << 16)
                          | ((u32)(u8)src[2] << 8)
                          | (u32)(u8)src[3];
                    src += 4;
                    bits_left = 32;
                }

                if ((s32)flags < 0) {
                    p = cb_v4[*src++];
                    ((u32 *)row0)[0] = p[0];
                    ((u32 *)row0)[1] = p[1];
                    ((u32 *)row1)[0] = p[2];
                    ((u32 *)row1)[1] = p[3];

                    p = cb_v4[*src++];
                    ((u32 *)row0)[2] = p[0];
                    ((u32 *)row0)[3] = p[1];
                    ((u32 *)row1)[2] = p[2];
                    ((u32 *)row1)[3] = p[3];

                    p = cb_v4[*src++];
                    ((u32 *)row2)[0] = p[0];
                    ((u32 *)row2)[1] = p[1];
                    ((u32 *)row3)[0] = p[2];
                    ((u32 *)row3)[1] = p[3];

                    p = cb_v4[*src++];
                    ((u32 *)row2)[2] = p[0];
                    ((u32 *)row2)[3] = p[1];
                    ((u32 *)row3)[2] = p[2];
                    ((u32 *)row3)[3] = p[3];
                } else {
                    p = cb_v1[*src++];
                    v = p[0];
                    ((u32 *)row0)[0] = v;
                    ((u32 *)row0)[1] = v;
                    ((u32 *)row1)[0] = v;
                    ((u32 *)row1)[1] = v;

                    v = p[1];
                    ((u32 *)row0)[2] = v;
                    ((u32 *)row0)[3] = v;
                    ((u32 *)row1)[2] = v;
                    ((u32 *)row1)[3] = v;

                    v = p[2];
                    ((u32 *)row2)[0] = v;
                    ((u32 *)row2)[1] = v;
                    ((u32 *)row3)[0] = v;
                    ((u32 *)row3)[1] = v;

                    v = p[3];
                    ((u32 *)row2)[2] = v;
                    ((u32 *)row2)[3] = v;
                    ((u32 *)row3)[2] = v;
                    ((u32 *)row3)[3] = v;
                }
            }

            row0 += 16;
            row1 += 16;
            row2 += 16;
            row3 += 16;

            flags <<= 1;
            bits_left--;
        }

        row0 += row_skip;
        row1 += row_skip;
        row2 += row_skip;
        row3 += row_skip;
    }
}

typedef void (*cb_dec_fn)(u8 *chunk, u8 *cb);
typedef void (*cb_post_fn)(u32 flag_arg, u32 extra_arg, u8 *cb);
typedef void (*v4_dec_fn)(u8 *dst, u32 stride, s32 w, s32 h, u8 *data, u32 cb0, u32 cb1, s32 mode);
typedef void (*v1_dec_fn)(u8 *dst, u32 stride, s32 w, s32 h, u8 *data, u32 cb0, u32 cb1);

static u32 read_be24(const u8 *p)
{
    u32 hi;
    u32 lo;

    hi = (u32)(*(const u16 *)(p + 0)) << 16;
    lo = (u32)(*(const u16 *)(p + 2));
    return (hi | lo) & 0x00FFFFFFU;
}

/* @func 0x060BF0A8 DECOMPILED */
s32 FUN_060bf0a8(u8 *src, u8 *dst, u32 stride, u8 *work_cb,
                 u32 unused_arg4, u32 bpp, u32 *cb_ptrs,
                 u32 flag_arg, u32 extra_arg)
{
    u8 frame_flags;
    u32 cb_half_sz;
    u32 cb_full_sz;
    cb_dec_fn fn_cb_dec;
    cb_post_fn fn_cb_post;
    v4_dec_fn fn_v4;
    v1_dec_fn fn_v1;
    u8 *frame_end;
    u8 *strip_end;
    u8 *work_cb1;
    u8 *cur_dst;
    u8 *cb_base;
    u8 *cb_base2;
    u32 cb_p0;
    u32 cb_p1;
    u16 num_strips;
    u16 strip;
    s16 y0;
    s16 x0;
    s16 y1;
    s16 x1;
    s32 strip_w;
    s32 strip_h;
    u8 cid;

    (void)unused_arg4;

    if (dst == (u8 *)0) {
        return 0;
    }

    frame_flags = src[0];
    if (frame_flags > 1) {
        return 0x0401;
    }

    if (bpp == 24U) {
        cb_half_sz = 0x1000U;
        cb_full_sz = 0x2000U;
        fn_cb_dec  = (cb_dec_fn)FUN_060be562;
        fn_cb_post = (cb_post_fn)FUN_060beb64;
        fn_v4      = (v4_dec_fn)FUN_060becd2;
        fn_v1      = (v1_dec_fn)FUN_060beea6;
    } else {
        cb_half_sz = 0x0800U;
        cb_full_sz = 0x1000U;
        fn_cb_dec  = (cb_dec_fn)0x060BE7EC;
        fn_cb_post = (cb_post_fn)0x060BEC14;
        fn_v4      = (v4_dec_fn)0x060567D8;
        fn_v1      = (v1_dec_fn)0x060568F8;
    }

    frame_end = src + read_be24(src);
    num_strips = *(u16 *)(src + 8);
    src += 12;

    work_cb1 = work_cb + cb_full_sz;
    cur_dst = (u8 *)0;
    strip_h = 0;

    for (strip = 0; strip < num_strips; strip++) {
        while (src[0] != 0x10 && src[0] != 0x11) {
            src += read_be24(src);
            if (src >= frame_end) {
                return 0x0402;
            }
        }

        y0 = *(s16 *)(src + 4);
        x0 = *(s16 *)(src + 6);
        y1 = *(s16 *)(src + 8);
        x1 = *(s16 *)(src + 10);
        strip_w = (s32)x1 - (s32)x0;
        strip_h = (s32)y1 - (s32)y0;

        if (cur_dst == (u8 *)0) {
            cur_dst = dst + (u32)((s32)y0 * (s32)stride) + ((s32)x0 << 1);
            cb_base = work_cb;
            cb_p0 = cb_ptrs[0];
            cb_p1 = cb_ptrs[1];
        } else {
            cur_dst += (u32)(strip_h * (s32)stride);
            if (frame_flags == 0) {
                FUN_06055f78(work_cb1, work_cb, cb_full_sz);
            }
            cb_base = work_cb1;
            cb_p0 = cb_ptrs[2];
            cb_p1 = cb_ptrs[3];
        }

        cb_base2 = cb_base + cb_half_sz;
        strip_end = src + read_be24(src);
        src += 12;

        while (src < strip_end) {
            cid = src[0];
            switch (cid) {
            case 0x20:
            case 0x21:
                fn_cb_dec(src, cb_base);
                if ((flag_arg & 0x80000000U) != 0) {
                    fn_cb_post(flag_arg, extra_arg, cb_base);
                }
                break;

            case 0x22:
            case 0x23:
                fn_cb_dec(src, cb_base2);
                if ((flag_arg & 0x80000000U) != 0) {
                    fn_cb_post(flag_arg, extra_arg, cb_base2);
                }
                break;

            case 0x30:
                fn_v4(cur_dst, stride, strip_w, strip_h, src + 4, cb_p0, cb_p1, 1);
                break;

            case 0x32:
                fn_v4(cur_dst, stride, strip_w, strip_h, src + 4, cb_p0, cb_p1, 0);
                break;

            case 0x31:
                fn_v1(cur_dst, stride, strip_w, strip_h, src + 4, cb_p0, cb_p1);
                break;

            default:
                break;
            }
            src += read_be24(src);
        }
    }

    return 0;
}

/* @func 0x060BF390 MATCHING */
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
/* Busy-wait delay loop: `cmp/pl` + `bt` keeps looping while the counter is
 * still positive. */
void FUN_060bf390(s32 n)
{
    do {
        n--;
    } while (n > 0);
}

/* @func 0x060BF39A DECOMPILED */
/* Bumps the +180 counter of every active slot-4 object whose +28 flags overlap
 * the argument mask, then notifies the object.
 *
 * Evidence:
 *   pool 0x060BF404 = 0x060C56FC (HIGH_WORK_RAM) is added to the per-object
 *   byte index, pool 0x060BF408 = 0x060B8BAE is the slot accessor and
 *   pool 0x060BF40C = 0x060B99D4 the notifier; r10 = arg1.
 *   The loop runs r14 = 0..31 (`mov #32,r3` / `cmp/hs r3,r14`), the index is
 *   passed in r4 (`mov r14,r4` in the jsr delay slot).
 *   `tst r4,r4` skips empty slots.  The slot accessor returns a pointer to the
 *   object pointer, so `mov.l @r4,r5` loads the object into r5 and r6 = r5.
 *   `add #52,r5` / `mov.l @(4,r5),r0` reads obj+56; only the value 4
 *   continues.
 *   The mask test is `mov.l @(28,r6),r2` + base, `mov.b @r2,r3`, `extu.b` on
 *   both sides, `and`, `tst`; `bt` skips the update.
 *   Inline pool word 0x060BF402 = 0x0080 is the offset added to r5 (already
 *   obj+52), so the counter is obj+52+0x80 = obj+180: incremented and stored
 *   in the jsr delay slot (`mov.l r3,@(r0,r5)`).
 *   The notifier is called with r4 = the slot pointer and r5 = obj+52. */
void FUN_060bf39a(u32 mask)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        u32 *slot = (u32 *)FUN_060b8bae(i);
        u8 *obj;
        u8 *sub;

        if (slot == 0)
            continue;

        obj = (u8 *)*slot;
        sub = obj + 52;
        if (*(u32 *)(sub + 4) != 4)
            continue;

        if (((*(u8 *)(*(u32 *)(obj + 28) + 0x060C56FC)) & (u8)mask) == 0)
            continue;

        *(u32 *)(sub + 128) += 1;
        FUN_060b99d4(slot, sub);
    }
}
