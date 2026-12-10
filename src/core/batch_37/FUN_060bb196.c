/* ROM 0x060BB196 */
// @func 0x060BB196 DECOMPILED
#include "sh2.h"

extern s32 FUN_060baaa4(u32 *src_desc, u8 *ctx_hdr);

typedef s32 (*callback_mode4_t)(u32 arg0, u32 arg1);
typedef void (*xfer_func_t)(u32 dst, u32 dst_stride, u32 src, u32 src_stride, u32 len);

/* Executes a single transfer step on stream context `ctx`. In mode 4 (sub+56),
 * invokes the custom callback at sub+40 and updates descriptor sizes; otherwise
 * dispatches through the 12-byte-stride transfer table at 0x060C5960 (forcing
 * index 3 when the destination address falls in Low Work RAM or A-Bus). */
s32 FUN_060bb196(u8 *ctx)
{
    u8 *sub;
    u32 *src_desc;
    u32 *dst_desc;
    s32 mode;
    s32 ret;
    u32 prod;
    u32 dst;
    u32 dst_stride;
    u32 src;
    u32 src_stride;
    u32 len;
    u32 masked;
    s8 tbl_idx;
    s8 tbl_off;
    xfer_func_t xfer;

    sub = ctx + 108;
    src_desc = *(u32 **)(sub + 12);
    dst_desc = *(u32 **)(sub + 16);
    mode = *(s32 *)(sub + 56);

    if (mode == 4) {
        ret = ((callback_mode4_t)(*(u32 *)(sub + 40)))(*(u32 *)(sub + 36), src_desc[3]);
        if (ret < 0) {
            src_desc[2] = (u32)ret;
            return 0;
        }
        src_desc[3] = (u32)ret;
        dst_desc[3] = (u32)ret;
        prod = *(u32 *)(sub + 44) * (u32)ret;
        src_desc[2] = prod;
        dst_desc[2] = prod;
        *(u32 *)(sub + 32) = prod;
        return 1;
    }

    if (*(u32 *)(sub + 32) == 0) {
        if (FUN_060baaa4(src_desc, ctx + 12) == 0) {
            return 0;
        }
    }

    src_stride = src_desc[1];
    src = src_desc[0] + *(u32 *)(sub + 32) * src_stride;
    dst_stride = dst_desc[1];
    dst = dst_desc[0];
    len = dst_desc[2];

    masked = dst & 0x0FFFFFFFUL;
    if ((masked >= 0x00200000UL && masked < 0x00300000UL) ||
        (masked >= 0x02000000UL && masked < 0x05900000UL)) {
        tbl_idx = 3;
    } else {
        tbl_idx = (s8)(*(s32 *)(sub + 56));
    }

    tbl_off = (s8)((tbl_idx << 2) + (tbl_idx << 3));
    xfer = *(xfer_func_t *)(0x060C5960UL + (s32)tbl_off + 4);
    xfer(dst, dst_stride, src, src_stride, len);

    *(u32 *)(sub + 32) += len;
    return 1;
}
