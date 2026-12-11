/* Translation unit tu_0603f7a4 (0x0603F7A4..0x06040044, 2208 bytes) */
#include "sh2.h"

extern void FUN_0603f56a(s16 *rect, const s16 *origin);
extern void FUN_0603f518(s32 prio, u16 draw_mode, u16 color,
                         const s16 *rect, u16 gour_tbl_no);
extern void FUN_060b0714(s32 prio, u16 dir, u16 draw_mode, u16 color,
                         u16 char_no, const s16 *rect, u16 gour_tbl_no);
extern void FUN_060affc4(s32 prio, const void *clip);
extern void FUN_060b0514(s32 prio, u16 dir, u16 draw_mode, u16 color,
                         u16 char_no, const s16 *xy, u16 gour_tbl_no);
extern void FUN_06041204(void);
extern void FUN_060af756(u16 char_no, s32 a1, u16 color, s32 w, s32 h,
                         const void *src);
extern void FUN_06007ac8(u32 dst_index, u32 count, const void *src);
extern void FUN_0602c84c(u32 a0, u32 a1, u32 a2);
extern void FUN_0603f664(u8 *p, s32 n, s32 step);
extern void FUN_06005b24(void);

void FUN_0603ffa6(u8 *p);

/* @func 0x0603F7A4 DECOMPILED */
void FUN_0603f7a4(void)
{
    u8 *win;
    s32 win_cnt;
    s16 *win_rect;
    s8 flags;
    s16 w;
    s16 h;
    u8 *text_ptr;
    s32 char_cnt;
    u8 ch;
    s16 *glyph;
    s8 mode;
    u8 anim;
    s16 frame;
    u8 *actor;
    s8 val;
    u16 dir;
    s16 base_char;

    if (*(volatile s16 *)0x060A694C == 0) {
        *(volatile s16 *)0x060A6962 = 0;
        FUN_06041204();
        return;
    }

    win = (u8 *)0x060A630C;
    for (win_cnt = 8; win_cnt != 0; win_cnt--) {
        s16 rect[4];
        win_rect = (s16 *)(win + 4);
        flags = *(s8 *)win;
        if ((u32)(s32)flags < 4U) {
            if (flags & 1) {
                base_char = *(volatile s16 *)0x060A6950;
                    w = (s16)(win_rect[2] - win_rect[0]);
                    h = (s16)(win_rect[3] - win_rect[1]);

                    /* Window background fill */
                    rect[0] = 0;
                    rect[1] = 0;
                    rect[2] = (s16)(w - 1);
                    rect[3] = (s16)(h - 1);
                    FUN_0603f56a(rect, win_rect);
                    FUN_0603f518(0x03BF, 0x08C0, 0x53C2, rect, 0xFFFF);

                    /* Top border */
                    rect[0] = 8;
                    rect[1] = -16;
                    rect[2] = (s16)(w - 9);
                    rect[3] = -1;
                    FUN_0603f56a(rect, win_rect);
                    FUN_060b0714(0x03BF, 0, 0x0880, 0x53C0,
                                 (u16)(base_char + 2), rect, 0xFFFF);

                    /* Bottom border */
                    rect[0] = 0;
                    rect[1] = h;
                    rect[2] = (s16)(w - 17);
                    rect[3] = (s16)(h + 7);
                    FUN_0603f56a(rect, win_rect);
                    FUN_060b0714(0x03BF, 0, 0x0880, 0x53C0,
                                 (u16)(base_char + 4), rect, 0xFFFF);

                    /* Left border */
                    rect[0] = -16;
                    rect[1] = 0;
                    rect[2] = -1;
                    rect[3] = (s16)(h - 9);
                    FUN_0603f56a(rect, win_rect);
                    FUN_060b0714(0x03BF, 0, 0x0880, 0x53C0,
                                 (u16)(base_char + 1), rect, 0xFFFF);

                    /* Right border */
                    rect[0] = w;
                    rect[1] = 0;
                    rect[2] = (s16)(w + 16);
                    rect[3] = (s16)(h - 17);
                    FUN_0603f56a(rect, win_rect);
                    FUN_060b0714(0x03BF, 0, 0x0880, 0x53C0,
                                 (u16)(base_char + 6), rect, 0xFFFF);

                    /* Lower-right edge piece */
                    rect[0] = w;
                    rect[1] = (s16)(h - 16);
                    rect[2] = (s16)(w + 16);
                    rect[3] = (s16)(h - 1);
                    FUN_0603f56a(rect, win_rect);
                    FUN_060b0714(0x03BF, 0, 0x0880, 0x53C0,
                                 (u16)(base_char + 7), rect, 0xFFFF);

                    /* Top-left corner */
                    rect[0] = -16;
                    rect[1] = -16;
                    rect[2] = 7;
                    rect[3] = -1;
                    FUN_0603f56a(rect, win_rect);
                    FUN_060b0714(0x03BF, 0, 0x0880, 0x53C0,
                                 (u16)base_char, rect, 0xFFFF);

                    /* Top-right corner */
                    rect[0] = (s16)(w - 8);
                    rect[1] = -16;
                    rect[2] = (s16)(w + 15);
                    rect[3] = -1;
                    FUN_0603f56a(rect, win_rect);
                    FUN_060b0714(0x03BF, 0, 0x0880, 0x53C0,
                                 (u16)(base_char + 5), rect, 0xFFFF);

                    /* Bottom-left corner */
                    rect[0] = -16;
                    rect[1] = (s16)(h - 8);
                    rect[2] = -1;
                    rect[3] = (s16)(h + 15);
                    FUN_0603f56a(rect, win_rect);
                    FUN_060b0714(0x03BF, 0, 0x0880, 0x53C0,
                                 (u16)(base_char + 3), rect, 0xFFFF);

                    /* Bottom-right corner */
                    rect[0] = (s16)(w - 16);
                    rect[1] = h;
                    rect[2] = (s16)(w + 15);
                    rect[3] = (s16)(h + 15);
                    FUN_0603f56a(rect, win_rect);
                    FUN_060b0714(0x03BF, 0, 0x0880, 0x53C0,
                                 (u16)(base_char + 8), rect, 0xFFFF);
                }

                text_ptr = win + 35;
                FUN_060affc4(0x03BF, win + 12);
                for (char_cnt = *(s16 *)(win + 28); char_cnt != 0; char_cnt--) {
                    ch = *text_ptr++;
                    glyph = (s16 *)0x060A5E0C + ((s32)(u32)ch << 2);
                    rect[0] = glyph[0];
                    rect[1] = glyph[1];
                    rect[2] = glyph[2];
                    rect[3] = glyph[3];
                    FUN_0603f56a(rect, win_rect);
                    FUN_060b0714(0x03BF, 0, 0x0C80, 0xFFFF,
                                 (u16)(*(volatile s16 *)0x060A694E + (s16)(u16)ch),
                                 rect, 0xFFFF);
                }
            }
            win += 200;
        }

        anim = *(volatile u8 *)0x060A6961;
        mode = *(volatile s8 *)0x060A6960;
        if (mode == 0) {
            frame = (s16)((s32)(u32)anim >> 3);
            if (frame == 3) {
                frame = 1;
            }
            FUN_060b0514(0x03BF, 0, 0x0880, 0x53C0,
                         (u16)(*(volatile s16 *)0x060A6952 + frame),
                         (const s16 *)0x060A695C, 0xFFFF);
            *(volatile u8 *)0x060A6961 = (u8)((*(volatile u8 *)0x060A6961 + 1) & 31);
        } else if (mode == 1) {
            actor = *(u8 **)0x060A481C;
            val = *(s8 *)(actor + 251);
            FUN_060b0514(0x03BF, 0, 0x0880, 0x53E0,
                         (u16)(*(volatile s16 *)0x060A6954 + (s32)val * 3 +
                               ((s32)(u32)anim >> 4)),
                         (const s16 *)0x060A695C, 0xFFFF);
            *(volatile u8 *)0x060A6961 = (u8)((*(volatile u8 *)0x060A6961 + 1) & 31);
        } else if (mode == 2) {
            s16 pos[2];
            pos[0] = *(volatile s16 *)0x060A695C;
            pos[1] = *(volatile s16 *)0x060A695E;
            if (*(volatile u8 *)0x060A6961 & 16) {
                pos[0] = (s16)(pos[0] + 5);
            } else {
                pos[0] = (s16)(pos[0] + 2);
            }
            actor = *(u8 **)0x060A481C;
            val = *(s8 *)(actor + 251);
            dir = (*(volatile u8 *)0x060A6961 & 16) ? 16U : 0U;
            FUN_060b0514(0x03BF, dir, 0x0880, 0x53E0,
                         (u16)(*(volatile s16 *)0x060A6954 + (s32)val * 3 + 2),
                         pos, 0xFFFF);
            *(volatile u8 *)0x060A6961 = (u8)((*(volatile u8 *)0x060A6961 + 1) & 31);
        }

        *(volatile s16 *)0x060A6962 = 1;
    FUN_06041204();
}

/* @func 0x0603FC0E DECOMPILED */
void FUN_0603fc0e(void)
{
    s32 i;
    u8 *win;
    u16 *char_idx = (u16 *)0x060A1432;
    const u8 *src;

    *(u16 *)0x060A694C = 0;
    win = (u8 *)0x060A630C;
    for (i = 8; i != 0; i--) {
        *win = 0xFF;
        win += 200;
    }

    *(u16 *)0x060A6950 = *char_idx;
    FUN_060af756((*char_idx)++, 0, 0x53C0, 24, 16, (const void *)0x0607495C);
    FUN_060af756((*char_idx)++, 0, 0x53C0, 16,  8, (const void *)0x06074A1C);
    FUN_060af756((*char_idx)++, 0, 0x53C0,  8, 16, (const void *)0x06074A5C);
    FUN_060af756((*char_idx)++, 0, 0x53C0, 16, 24, (const void *)0x06074A9C);
    FUN_060af756((*char_idx)++, 0, 0x53C0,  8,  8, (const void *)0x06074B5C);
    FUN_060af756((*char_idx)++, 0, 0x53C0, 24, 16, (const void *)0x06074B7C);
    FUN_060af756((*char_idx)++, 0, 0x53C0, 16,  8, (const void *)0x06074C3C);
    FUN_060af756((*char_idx)++, 0, 0x53C0, 16, 16, (const void *)0x06074C7C);
    FUN_060af756((*char_idx)++, 0, 0x53C0, 32, 16, (const void *)0x06074CFC);

    *(s8 *)0x060A6960 = -1;
    *(u16 *)0x060A6952 = *char_idx;
    src = (const u8 *)0x06074DFC;
    for (i = 0; i < 3; i++) {
        FUN_060af756((*char_idx)++, 0, 0x53C0, 16, 16, src);
        src += 0x80;
    }

    *(u16 *)0x060A6954 = *char_idx;
    src = (const u8 *)0x06074F7C;
    for (i = 0; i < 9; i++) {
        FUN_060af756((*char_idx)++, 0, 0x53E0, 24, 16, src);
        src += 0xC0;
    }

    *(u16 *)0x060A694E = *char_idx;
}

/* @func 0x0603FEDE DECOMPILED */
u32 FUN_0603fede(s16 x1, s16 y1, s16 x2, s16 y2, s16 type, u32 cb)
{
    typedef struct { s8 type; u8 pad[199]; } WinSlot;
    WinSlot *wslot = (WinSlot *)0x060A630C;
    u32 slot;
    s16 *box;

    *(s16 *)0x060A694C = (s16)(*(s16 *)0x060A694C + 1);
    while (wslot->type >= 0) {
        wslot++;
    }
    slot = (u32)wslot;

    box = (s16 *)(slot + 4);
    box[0] = (s16)(x1 + 8);
    box[4] = (s16)(x1 + 8);
    ((s16 *)(slot + 4))[1] = (s16)(y1 + 8);
    ((s16 *)(slot + 4))[5] = (s16)(y1 + 8);
    ((s16 *)(slot + 4))[2] = (s16)(x2 - 8);
    ((s16 *)(slot + 4))[6] = (s16)(x2 - 8);
    ((s16 *)(slot + 4))[3] = (s16)(y2 - 8);
    ((s16 *)(slot + 4))[7] = (s16)(y2 - 8);

    *(s8 *)(slot + 0) = (s8)type;
    *(s16 *)(slot + 28) = 0;
    *(s16 *)(slot + 20) = 0;
    *(s16 *)(slot + 22) = 0;
    *(u32 *)(slot + 196) = cb;
    *(s16 *)(slot + 24) = 16;
    *(s16 *)(slot + 26) = 16;
    *(s16 *)(slot + 30) = 16;
    *(s16 *)(slot + 32) = 16;
    *(s8 *)(slot + 1) = *(s8 *)0x060BFC49;
    *(s8 *)(slot + 2) = 0;
    *(s8 *)(slot + 34) = 0;
    *(s8 *)(slot + 3) = 0;

    *(s8 *)0x060A48F9 = 0;
    FUN_06007ac8(0x02E0, 16, (const void *)0x0607493C);

    if (type < 4) {
        FUN_0603ffa6((u8 *)slot);
    }

    return slot;
}

/* @func 0x0603FFA6 DECOMPILED */
void FUN_0603ffa6(u8 *p)
{
    s16 i;

    if ((s8)*p >= 4) {
        *p = (u8)(*p - 4);
    }

    if (*p == 1) {
        FUN_0602c84c(0, 0, 1);
    }

    if ((s8)*p < 2) {
        for (i = 1; i <= 10; i += 2) {
            FUN_0603f664(p + 4, i, 10);
            FUN_06005b24();
            FUN_0603f664(p + 4, i + 1, 10);
            FUN_06005b24();
        }
    }
}

/* @func 0x06040010 DECOMPILED */
void FUN_06040010(u8 *a0)
{
    volatile u8 *flag = (volatile u8 *)0x060BFC49;

    *(volatile u16 *)(a0 + 0x18) = 16;
    *(volatile u16 *)(a0 + 0x1A) = 16;
    *(volatile u16 *)(a0 + 0x1E) = 16;
    *(volatile u16 *)(a0 + 0x20) = 16;
    a0[1] = *flag;
}
