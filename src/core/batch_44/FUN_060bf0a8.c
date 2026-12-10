/* ROM 0x060BF0A8 */
// @func 0x060BF0A8 DECOMPILED
#include "sh2.h"

extern void FUN_06055f78(void *dst, const void *src, u32 len);
extern void FUN_060be562(u8 *chunk, u8 *cb);
extern void FUN_060beb64(u32 flag_arg, u32 extra_arg, u8 *cb);
extern void FUN_060becd2(u8 *dst, u32 stride, s32 w, s32 h, u8 *data, u32 cb0, u32 cb1, s32 mode);
extern void FUN_060beea6(u8 *dst, u32 stride, s32 w, s32 h, u8 *data, u32 cb0, u32 cb1);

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
        fn_cb_dec  = FUN_060be562;
        fn_cb_post = FUN_060beb64;
        fn_v4      = FUN_060becd2;
        fn_v1      = FUN_060beea6;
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
