/* ROM 0x060AA9A6 */
// @func 0x060AA9A6 DECOMPILED
#include "sh2.h"

s32 FUN_060aa9a6(u8 *ctx)
{
    u8 *dst_hdr;
    u8 *src_hdr;
    s32 dst_cnt;
    s32 src_cnt;
    s32 skip;
    s32 copy_cnt;
    s32 fill_cnt;
    s32 dst_idx;
    s32 src_idx;
    s32 stride;
    s32 k;
    u8 *dst_p;
    u8 *src_p;

    if (*(s32 *)(ctx + 20) <= 0) {
        dst_hdr = *(u8 **)(ctx + 8);
        src_hdr = *(u8 **)(ctx + 12);
        dst_hdr[0] = src_hdr[0];
        dst_hdr[1] = src_hdr[1];
    } else {
        *(s32 *)(ctx + 20) -= 1;
    }

    dst_hdr = *(u8 **)(ctx + 8);
    src_hdr = *(u8 **)(ctx + 12);
    dst_cnt = (s32)dst_hdr[1];
    skip = *(s32 *)(ctx + 16);

    if (dst_cnt <= skip) {
        copy_cnt = 0;
        fill_cnt = 0;
        src_cnt = (s32)src_hdr[1];
        dst_idx = dst_cnt;
        src_idx = src_cnt;
        *(s32 *)(ctx + 16) = skip - dst_cnt;
    } else {
        src_cnt = (s32)src_hdr[1];
        dst_idx = skip;
        if (dst_cnt <= src_cnt) {
            copy_cnt = dst_cnt - skip;
            fill_cnt = 0;
            src_idx = skip;
        } else if (src_cnt <= skip) {
            copy_cnt = 0;
            fill_cnt = dst_cnt - skip;
            src_idx = src_cnt;
        } else {
            copy_cnt = src_cnt - skip;
            fill_cnt = dst_cnt - src_cnt;
            src_idx = skip;
        }
        *(s32 *)(ctx + 16) = 0;
    }

    while (copy_cnt > 0) {
        stride = (s32)*(u8 *)0x060C0C9C + 2;
        dst_p = *(u8 **)(ctx + 0) + (dst_idx * stride);
        src_p = *(u8 **)(ctx + 4) + (src_idx * stride);
        dst_p[0] = src_p[0];
        dst_p[1] = src_p[1];

        for (k = 0; k < (s32)*(u8 *)0x060C0C9C; k++) {
            stride = (s32)*(u8 *)0x060C0C9C + 2;
            dst_p = *(u8 **)(ctx + 0) + (dst_idx * stride) + k + 2;
            src_p = *(u8 **)(ctx + 4) + (src_idx * stride) + k + 2;
            *dst_p = *src_p;
        }

        *(s32 *)0x060C0CA4 += 1;
        if (*(s32 *)0x060C0CA4 >= (s32)*(u16 *)0x060C0C9A) {
            return 0;
        }
        src_idx++;
        dst_idx++;
        copy_cnt--;
    }

    while (fill_cnt > 0) {
        stride = (s32)*(u8 *)0x060C0C9C + 2;
        dst_p = *(u8 **)(ctx + 0) + (dst_idx * stride);
        dst_p[0] = 0xF0;
        dst_p[1] = 15;

        *(s32 *)0x060C0CA4 += 1;
        if (*(s32 *)0x060C0CA4 >= (s32)*(u16 *)0x060C0C9A) {
            return 0;
        }
        dst_idx++;
        fill_cnt--;
    }

    stride = (s32)*(u8 *)0x060C0C9C + 2;
    *(u8 **)(ctx + 0) += (s32)(*(u8 **)(ctx + 8))[1] * stride;
    *(u8 **)(ctx + 4) += (s32)(*(u8 **)(ctx + 12))[1] * stride;
    *(u8 **)(ctx + 8) += 2;
    *(u8 **)(ctx + 12) += 2;
    return 1;
}
