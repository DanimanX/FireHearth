/* ROM 0x060403CC */
// @func 0x060403CC DECOMPILED
#include "sh2.h"

extern void FUN_06040238(u8 *ctx);
extern void FUN_0604020a(u8 *ctx);
extern void FUN_060af756(u16 char_no, u16 color_mode, u16 color,
                         u16 width, u16 height, const void *src);
extern void FUN_060400b2(u8 *ctx, s8 arg1);

void FUN_060403cc(u8 *ctx, s16 ch, s16 width, s16 height, u8 no_wrap)
{
    u8 *prev_ch_ptr;
    s8 *kern_tbl;
    u8 *glyph;
    u8 *slot_ptr;
    u8 slot;
    s8 kern;
    s32 x_end;
    s16 count;
    s16 *rect;
    s16 rx;
    s16 ry;

    prev_ch_ptr = (u8 *)0x0607A87D;
    kern_tbl = (s8 *)0x0607853C;

    if (ch == 32) {
        x_end = (s32)*(s16 *)(ctx + 4) + (s32)*(s16 *)(ctx + 20)
                + ((s32)*(s16 *)(ctx + 32) / 3);
        if (x_end > (s32)*(s16 *)(ctx + 8) + 1) {
            FUN_06040238(ctx);
        }
        FUN_0604020a(ctx);
        if (*(s16 *)(ctx + 20) > 0) {
            *(s16 *)(ctx + 20) = (s16)(*(s16 *)(ctx + 20)
                                       + ((s32)*(s16 *)(ctx + 32) / 3));
        }
        *(s16 *)(ctx + 20) = (s16)(*(s16 *)(ctx + 20)
                                   - (s32)kern_tbl[*prev_ch_ptr]);
        *prev_ch_ptr = 0;
        return;
    }

    glyph = (u8 *)(0x0607563C + (((s32)ch - 33) << 7));
    slot_ptr = *(u8 **)0x060A6958 - 1;
    *(u8 **)0x060A6958 = slot_ptr;
    slot = *slot_ptr;

    if (no_wrap == 0) {
        kern = kern_tbl[(s16)((ch - 32) * 95) + (s32)*prev_ch_ptr];
        *(s16 *)(ctx + 20) = (s16)(*(s16 *)(ctx + 20) - (s32)kern);
        x_end = (s32)*(s16 *)(ctx + 4) + (s32)*(s16 *)(ctx + 20)
                + (s32)width - (s32)kern_tbl[ch - 32];
        if (x_end > (s32)*(s16 *)(ctx + 8) + 1) {
            FUN_06040238(ctx);
        }
        FUN_0604020a(ctx);
    }

    count = *(s16 *)(ctx + 28);
    *(s16 *)(ctx + 28) = (s16)(count + 1);
    *(u8 *)(ctx + 35 + count) = slot;

    FUN_060af756((u16)(*(s16 *)0x060A694E + (s16)slot),
                 0, 0x52E0, 16, 16, (const void *)glyph);

    rect = (s16 *)(0x060A5E0C + ((s32)(s16)slot << 3));
    rx = *(s16 *)(ctx + 20);
    ry = (s16)(*(s16 *)(ctx + 22) + *(s16 *)(ctx + 30) - height);
    rect[0] = rx;
    rect[1] = ry;
    rect[2] = (s16)(rx + width - 1);
    rect[3] = (s16)(ry + height - 1);

    if (*(s8 *)ctx < 4) {
        FUN_060400b2(ctx, *(s8 *)(ctx + 1));
    }

    *(s16 *)(ctx + 20) = (s16)(*(s16 *)(ctx + 20) + *(s16 *)(ctx + 32));
    *prev_ch_ptr = (u8)(ch - 32);
}
