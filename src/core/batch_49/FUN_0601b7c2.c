/* ROM 0x0601B7C2 */
// @func 0x0601B7C2 DECOMPILED
#include "sh2.h"

extern void FUN_0601bac0(s16 *out_x, s16 *out_y, u8 *pos);
extern void FUN_0601bb12(s16 *out_x, s16 *out_y, u8 *pos);
extern void FUN_0601ba90(s32 *out_x, s32 *out_y, u8 *pos);
extern void FUN_0601baf2(s32 *out_x, s32 *out_y, u8 *pos);
extern u16  FUN_0600ad84(s16 char_no);
extern u16  FUN_0600ada4(s16 char_no);
extern void FUN_060af91c(s16 char_no);
extern void FUN_060af756(u16 char_no, u16 color_mode, u16 color,
                         u16 width, u16 height, const void *src);
extern void FUN_0600b7c0(u8 *actor, u8 *part, s16 x, s16 y, s16 char_no);
extern void FUN_0600b8a6(u8 *actor, u8 *part, s16 x, s16 y, s16 char_no);
extern void FUN_0600bacc(u8 *actor, u8 *part, s32 x, s32 y, s16 char_no);

void FUN_0601b7c2(u8 *actor)
{
    s16 state;
    u16 flags;
    u8 *part;
    u8 *bank;
    s16 char_no;
    s16 draw_main;
    s16 draw_shadow;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s32 x1_32;
    s32 y1_32;
    s32 x2_32;
    s32 y2_32;
    u16 idx;
    u32 hdr_off;
    u16 *p;
    u16 pal_idx;
    u16 w;
    u16 h;
    u16 cur_w;
    u16 cur_h;
    s16 last;

    state = *(s16 *)(actor + 62);
    if (state == -3 || state == -1) {
        return;
    }

    flags = *(u16 *)(actor + 108);
    if ((flags & 0x0040U) != 0 || (flags & 0x0080U) != 0 ||
        *(u32 *)0x060A143C != 0 || *(u32 *)0x060A1440 != 0) {
        part = *(u8 **)(actor + 68);
        bank = *(u8 **)(actor + 168);
        char_no = *(s16 *)(actor + 112);
        flags = *(u16 *)(actor + 108);

        draw_main = ((flags & 0x0001U) == 0) ? 1 : 0;
        draw_shadow = ((flags & 0x0004U) == 0) ? 1 : 0;

        if (draw_main != 0) {
            FUN_0601ba90(&x1_32, &y1_32, actor + 8);
        }
        if (draw_shadow != 0) {
            FUN_0601baf2(&x2_32, &y2_32, actor + 8);
        }

        for (;;) {
            idx = (u16)(*(u16 *)(part + 4) & 0x7FFFU);
            hdr_off = *(u32 *)(bank + ((u32)idx << 2) + 4) & ~3U;
            p = (u16 *)(bank + hdr_off + 2);
            pal_idx = *p++;
            w = *p++;
            h = *p++;

            cur_w = FUN_0600ad84(char_no);
            cur_h = FUN_0600ada4(char_no);
            if ((s32)((u32)w * (u32)h) > (s32)((u32)cur_w * (u32)cur_h)) {
                FUN_060af91c(char_no);
            }

            FUN_060af756((u16)char_no, 0,
                         (u16)(((u32)pal_idx << 4) & 0x03F0U),
                         w, h, (const void *)p);

            if (draw_main != 0) {
                FUN_0600bacc(actor, part, x1_32, y1_32, char_no);
            }

            last = *(s16 *)(part + 4);
            char_no++;
            if (last < 0) {
                break;
            }
            part += 8;
        }
        return;
    }

    part = *(u8 **)(actor + 68);
    bank = *(u8 **)(actor + 168);
    char_no = *(s16 *)(actor + 112);
    flags = *(u16 *)(actor + 108);

    draw_main = ((flags & 0x0001U) == 0) ? 1 : 0;
    draw_shadow = ((flags & 0x0004U) == 0) ? 1 : 0;

    if (draw_main != 0) {
        FUN_0601bac0(&x1, &y1, actor + 8);
    }
    if (draw_shadow != 0) {
        FUN_0601bb12(&x2, &y2, actor + 8);
    }

    for (;;) {
        idx = (u16)(*(u16 *)(part + 4) & 0x7FFFU);
        hdr_off = *(u32 *)(bank + ((u32)idx << 2) + 4) & ~3U;
        p = (u16 *)(bank + hdr_off + 2);
        pal_idx = *p++;
        w = *p++;
        h = *p++;

        cur_w = FUN_0600ad84(char_no);
        cur_h = FUN_0600ada4(char_no);
        if ((s32)((u32)w * (u32)h) > (s32)((u32)cur_w * (u32)cur_h)) {
            FUN_060af91c(char_no);
        }

        FUN_060af756((u16)char_no, 0,
                     (u16)(((u32)pal_idx << 4) & 0x03F0U),
                     w, h, (const void *)p);

        if (draw_main != 0) {
            FUN_0600b7c0(actor, part, x1, y1, char_no);
        }

        if ((s32)(u32)pal_idx < 52 || (s32)(u32)pal_idx > 53) {
            if (draw_shadow != 0 && (*(u16 *)(part + 6) & 0x0010U) == 0) {
                FUN_0600b8a6(actor, part, x2, y2, char_no);
            }
        }

        last = *(s16 *)(part + 4);
        char_no++;
        if (last < 0) {
            break;
        }
        part += 8;
    }
}
