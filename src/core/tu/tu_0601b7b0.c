/* Translation unit tu_0601b7b0 (0x0601B7B0..0x0601BA90) */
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

/* @func 0x0601B7B0 DECOMPILED */
void FUN_0601b7b0(u32 value, u32 index)
{
    *(u32 *)(0x0609AB30u + (s32)(s8)(index * 36u)) = value;
}

typedef struct {
    u8  pad0[8];
    u8  pos[54];
    s16 state;
    u8  pad40[4];
    u8 *part;
    u8  pad48[36];
    u16 flags;
    u8  pad6e[2];
    s16 char_no;
    u8  pad72[54];
    u8 *bank;
} Actor_0601b7c2;

static void FUN_0601b800(Actor_0601b7c2 *actor);
static void FUN_0601b970(Actor_0601b7c2 *actor);

/* @func 0x0601B7C2 DECOMPILED */
void FUN_0601b7c2(Actor_0601b7c2 *actor)
{
    u16 flags;

    if (actor->state == -3 || actor->state == -1) {
        return;
    }
    flags = actor->flags;
    if ((flags & 0x0040U) != 0 || (flags & 0x0080U) != 0 ||
        *(u32 *)0x060A143C != 0 || *(u32 *)0x060A1440 != 0) {
        FUN_0601b970(actor);
    } else {
        FUN_0601b800(actor);
    }
}

static void FUN_0601b800(Actor_0601b7c2 *actor)
{
    u8 *part = actor->part;
    u8 *bank = actor->bank;
    s16 char_no = actor->char_no;
    u16 f2 = actor->flags;
    s16 draw_main = ((f2 & 0x0001U) == 0);
    u16 draw_shadow = ((f2 & 0x0004U) == 0);
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;

    if (draw_main != 0) {
        FUN_0601bac0(&x1, &y1, actor->pos);
    }
    if (draw_shadow != 0) {
        FUN_0601bb12(&x2, &y2, actor->pos);
    }

    for (;;) {
        u32 idx = *(u16 *)(part + 4) & 0x7FFFU;
        u32 hdr_off = (*(u32 *)(bank + (idx << 2) + 4) >> 2) << 2;
        u16 *p = (u16 *)(bank + hdr_off + 2);
        u16 pal_idx = *p++;
        u16 w = *p++;
        u16 h = *p++;
        u16 cur_w = FUN_0600ad84(char_no);
        u16 cur_h = FUN_0600ada4(char_no);
        s16 last;

        if ((s32)((u32)w * (u32)h) > (s32)((u32)cur_w * (u32)cur_h)) {
            FUN_060af91c(char_no);
        }

        FUN_060af756((u16)char_no, 0,
                     (u16)(((u32)pal_idx << 4) & 0x03F0U),
                     w, h, (const void *)p);

        if (draw_main != 0) {
            FUN_0600b7c0((u8 *)actor, part, x1, y1, char_no);
        }

        if ((s32)(u32)pal_idx < 52 || (s32)(u32)pal_idx > 53) {
            if (draw_shadow != 0 && (*(u16 *)(part + 6) & 0x0010U) == 0) {
                FUN_0600b8a6((u8 *)actor, part, x2, y2, char_no);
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

static void FUN_0601b970(Actor_0601b7c2 *actor)
{
    u8 *part = actor->part;
    u8 *bank = actor->bank;
    s16 char_no = actor->char_no;
    u16 f2 = actor->flags;
    s16 draw_main = ((f2 & 0x0001U) == 0);
    u16 draw_shadow = ((f2 & 0x0004U) == 0);
    s32 x1_32;
    s32 y1_32;
    s32 x2_32;
    s32 y2_32;

    if (draw_main != 0) {
        FUN_0601ba90(&x1_32, &y1_32, actor->pos);
    }
    if (draw_shadow != 0) {
        FUN_0601baf2(&x2_32, &y2_32, actor->pos);
    }

    for (;;) {
        u32 idx = *(u16 *)(part + 4) & 0x7FFFU;
        u32 hdr_off = (*(u32 *)(bank + (idx << 2) + 4) >> 2) << 2;
        u16 *p = (u16 *)(bank + hdr_off + 2);
        u16 pal_idx = *p++;
        u16 w = *p++;
        u16 h = *p++;
        u16 cur_w = FUN_0600ad84(char_no);
        u16 cur_h = FUN_0600ada4(char_no);
        s16 last;

        if ((s32)((u32)w * (u32)h) > (s32)((u32)cur_w * (u32)cur_h)) {
            FUN_060af91c(char_no);
        }

        FUN_060af756((u16)char_no, 0,
                     (u16)(((u32)pal_idx << 4) & 0x03F0U),
                     w, h, (const void *)p);

        if (draw_main != 0) {
            FUN_0600bacc((u8 *)actor, part, x1_32, y1_32, char_no);
        }

        last = *(s16 *)(part + 4);
        char_no++;
        if (last < 0) {
            break;
        }
        part += 8;
    }
}
