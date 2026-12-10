/* ROM 0x0604029C */
// @func 0x0604029C DECOMPILED
#include "sh2.h"

extern void FUN_06040238(u8 *win);
extern void FUN_0604020a(u8 *win);
extern void FUN_060af756(s32 slot, s32 arg1, s32 attr, s32 width, s32 height, void *data);
extern void FUN_060400b2(u8 *win, s32 arg1);

/* Renders a single character `ch` (width `w`, height `h`) into text window
 * `win`, wrapping the line via FUN_06040238 if it overflows, allocating a
 * sprite slot from the stack at *0x060A6958, uploading the 16x16 glyph via
 * FUN_060af756, recording its screen rectangle in 0x060A5E0C, and advancing
 * the cursor X at win+20. */
void FUN_0604029c(u8 *win, s16 ch, s16 w, s16 h)
{
    u8 *font_hdr;
    u8 *glyph;
    u8 **slot_sp;
    u8 *slot_ptr;
    u8 slot_idx;
    s8 kern;
    s16 count;
    s16 *rect;
    s16 x;
    s16 y;

    if ((s32)(*(s16 *)(win + 4)) + (s32)(*(s16 *)(win + 20)) + (s32)w >
        (s32)(*(s16 *)(win + 8)) + 1) {
        FUN_06040238(win);
    }

    FUN_0604020a(win);

    if (ch != 32) {
        font_hdr = *(u8 **)(win + 196);
        glyph = font_hdr + *(u32 *)(font_hdr + 4) + ((s32)(ch - 33) << 7);

        slot_sp = (u8 **)0x060A6958;
        slot_ptr = *slot_sp - 1;
        *slot_sp = slot_ptr;
        slot_idx = *slot_ptr;

        kern = ((const s8 *)0x0607853C)[*(volatile u8 *)0x0607A87D];
        *(s16 *)(win + 20) = (s16)(*(s16 *)(win + 20) - kern);

        count = *(s16 *)(win + 28);
        *(s16 *)(win + 28) = (s16)(count + 1);
        win[35 + count] = slot_idx;

        FUN_060af756((s32)(*(volatile s16 *)0x060A694E) + (s32)slot_idx,
                     0,
                     0x52E0,
                     16,
                     16,
                     glyph);

        rect = (s16 *)(0x060A5E0CUL + ((s32)(s16)slot_idx << 3));
        x = *(s16 *)(win + 20);
        y = (s16)(*(s16 *)(win + 22) + *(s16 *)(win + 30) - h);
        rect[0] = x;
        rect[1] = y;
        rect[2] = (s16)(x + w - 1);
        rect[3] = (s16)(y + h - 1);

        if (*(s8 *)win < 4) {
            FUN_060400b2(win, (s32)(*(s8 *)(win + 1)));
        }
    }

    *(s16 *)(win + 20) = (s16)(*(s16 *)(win + 20) + *(s16 *)(win + 32));
    *(volatile u8 *)0x0607A87D = 0;
}
