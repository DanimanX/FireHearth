/* Translation unit tu_06040644 (0x06040644..0x06040F7C, 2360 bytes) */
#include "sh2.h"

#define G_0607853C ((s8 *)0x0607853C)
#define G_0607A87D (*(u8 *)0x0607A87D)
#define G_060A6960 (*(s8 *)0x060A6960)
#define G_060BFC49 (*(s8 *)0x060BFC49)

extern void FUN_06005b24(void);
extern void FUN_060190e0(void);
extern u32  FUN_0602c84c(s16 bank, s16 id, s32 ch);
extern void FUN_0602c8ca(u32 handle);
extern void FUN_0602d184(u16 id, s32 vol, s32 arg2);
extern void FUN_06030a0c(s32 sel);
extern void FUN_06040010(u8 *ctx);
extern void FUN_060400b2(u8 *ctx, s8 arg);
extern void FUN_0604010a(u8 *ctx);
extern void FUN_06040144(u8 *ctx, u32 arg);
extern void FUN_06040238(u8 *ctx);
extern void FUN_0604029c(u8 *ctx, u32 ch, s16 x, s16 y);
extern void FUN_060403cc(u8 *ctx, u32 ch, s16 x, s16 y, s32 arg4);
extern void FUN_06040562(u8 *ctx);
extern s16  FUN_060405ec(u8 **pp);
extern void FUN_0604104c(void *res, u32 slot, u32 sub, u8 *str);
extern void FUN_060410e8(u32 idx);
extern void FUN_06041174(void);

typedef struct {
    u8 pad00[0x18];
    s16 f18;
    s16 f1a;
    s16 f1c;
    s16 f1e;
    s16 f20;
} Obj06040cee;

typedef struct {
    u8 pad00[3];
    s8 f03;
    s16 f04;
    s16 f06;
    s16 f08;
    u8 pad0a[10];
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1a;
    u8 pad1c[2];
    s16 f1e;
    s16 f20;
    u8 pad22[0xA2];
    u8 *fC4;
} Win0604;

typedef struct {
    s16 x;
    s16 y;
} Cursor0604;

s8   FUN_06040cca(u8 *p, s8 a1);
void FUN_06040cee(Obj06040cee *obj, s16 a, s16 b, s16 c);
void FUN_06040d1a(void);
s32  FUN_06040d8e(Win0604 *win);
s32  FUN_06040e4c(Win0604 *win, s16 count);

/* @func 0x06040644 DECOMPILED */
s16 FUN_06040644(Win0604 *ctx, u8 *char_buffer)
{
    s32 char_index;
    s32 accumulated_width;
    s32 line_height;
    s8 current_char;
    s8 prev_char;
    s32 tab_stop;
    s32 space_step;
    s8 *width_table;
    s32 last_space;

    char_index = 0;
    last_space = 0;
    width_table = G_0607853C;

    accumulated_width = ctx->f14;
    line_height = ctx->f18;
    prev_char = (s8)G_0607A87D;
    tab_stop = ctx->f20;
    space_step = tab_stop / 3;

    while ((current_char = (s8)char_buffer[char_index]) != 0) {
        if (current_char == 125) {
            return -1;
        }
        if (current_char == 32) {
            if (ctx->f04 + accumulated_width + line_height > ctx->f08 + 1) {
                return (s16)char_index;
            }
            accumulated_width -= width_table[(s8)prev_char];
            accumulated_width += space_step;
            prev_char = 0;
            last_space = char_index;
        } else {
            accumulated_width -= width_table[(s16)(current_char - 32) * 95 + (s8)prev_char];
            if (ctx->f04 + accumulated_width + line_height > ctx->f08 + 1) {
                return (s16)last_space;
            }
            accumulated_width += tab_stop;
            prev_char = (s8)(current_char - 32);
        }
        char_index++;
    }

    return (s16)char_index;
}

/* @func 0x06040710 DECOMPILED */
void FUN_06040710(Win0604 *ctx, s16 msg_id)
{
    u8 *msg_table;
    u8 *p;
    u8 *wrap_ptr;
    u8 *flags;
    u8 in_brace;
    u8 ch;
    u8 prev_ch;
    s16 w;
    u16 t1;
    u16 t2;
    u16 target;
    s32 cnt;
    u16 saved;

    flags = (u8 *)0x060BFC6A;
    in_brace = 0;
    wrap_ptr = (u8 *)0;
    prev_ch = 0;

    msg_table = ctx->fC4;
    msg_table += *(u32 *)msg_table;
    p = msg_table + *(u32 *)(msg_table + ((s32)msg_id << 2));

    *(u8 *)0x0607A87D = 0;

    while (*(s8 *)0x060A48F9 == 0 && ctx->f03 == 0 && (ch = *p++) != 0) {
        if (in_brace != 0) {
            if (ch == 125) {
                in_brace = 0;
                if (prev_ch != 32 && ctx->f14 > 0) {
                    FUN_060403cc((u8 *)ctx, 32, ctx->f18, ctx->f1a, 0);
                }
                continue;
            }
            FUN_060403cc((u8 *)ctx, (u32)ch, ctx->f18, ctx->f1a, 0);
            if (p == wrap_ptr) {
                if (ctx->f14 > 0) {
                    FUN_06040238((u8 *)ctx);
                }
                p++;
                w = FUN_06040644(ctx, p);
                if (w > 0) {
                    wrap_ptr = p + w;
                } else if (w == -1) {
                    wrap_ptr = (u8 *)0;
                } else {
                    w = FUN_06040644(ctx, p);
                    if (w > 0) {
                        wrap_ptr = p + w;
                    } else {
                        wrap_ptr = (u8 *)0;
                    }
                }
            }
            continue;
        }

        if (ch >= 32) {
            FUN_0604029c((u8 *)ctx, (u32)ch, ctx->f18, ctx->f1a);
            continue;
        }

        if (ch >= 28) {
            FUN_0604029c((u8 *)ctx,
                         (((u32)ch - 27) << 8) + (u32)(*p++),
                         ctx->f18, ctx->f1a);
            continue;
        }

        switch (ch) {
        case 1:
            FUN_06040010((u8 *)ctx);
            break;

        case 2:
            FUN_06040562((u8 *)ctx);
            break;

        case 3:
            FUN_06040cca((u8 *)ctx, (s8)(*p++));
            break;

        case 4:
            FUN_060400b2((u8 *)ctx, (s8)(*p++));
            break;

        case 5:
            t1 = (u16)FUN_060405ec(&p);
            FUN_06040710(ctx, (s16)t1);
            break;

        case 6:
            target = (u16)FUN_060405ec(&p);
            p = msg_table + *(u32 *)(msg_table + ((u32)target << 2));
            break;

        case 7:
            FUN_06040144((u8 *)ctx, (u32)(*p++));
            break;

        case 8:
        case 9:
            break;

        case 10:
            FUN_06040238((u8 *)ctx);
            break;

        case 11:
            t1 = (u16)FUN_060405ec(&p);
            t2 = (u16)FUN_060405ec(&p);
            ctx->f14 = (s16)t1;
            ctx->f16 = (s16)t2;
            *(u8 *)0x0607A87D = 0;
            break;

        case 12:
            FUN_0604010a((u8 *)ctx);
            break;

        case 13:
            t1 = (u16)(*p++);
            t2 = (u16)(*p++);
            FUN_06040cee((Obj06040cee *)ctx, (s16)(t1 + 1), (s16)(t2 + 1), 0);
            break;

        case 14:
            ctx->f20 = (s16)((u32)(*p++) + 1);
            break;

        case 15:
            FUN_06040cee((Obj06040cee *)ctx, 0, 0, (s16)((*p++) + 1));
            break;

        case 16:
            saved = (u16)ctx->f20;
            ctx->f20 = (s16)((s32)saved / 3);
            FUN_0604029c((u8 *)ctx, 32, ctx->f18, ctx->f1a);
            ctx->f20 = (s16)saved;
            break;

        case 17:
            t1 = (u16)(*p++);
            if (t1 == 0xFF) {
                FUN_06041174();
            } else if (t1 >= 6) {
                FUN_060410e8((u32)t1 - 6);
            } else {
                t2 = (u16)(*p++);
                FUN_0604104c((void *)ctx->fC4, (u32)t1, (u32)t2, p);
                while (*p++ != 0) {
                }
            }
            break;

        case 18:
            t1 = (u16)FUN_060405ec(&p);
            if (t1 == 0) {
                while (*(u32 *)0x060A4920 != 0 &&
                       ((~*(u16 *)0x060A13D0) & 0x70) != 0) {
                    FUN_06005b24();
                }
            } else {
                FUN_0602d184((u16)(t1 - 1), 128, 0);
                while (*(s8 *)0x060A4924 == 0) {
                    FUN_06005b24();
                }
            }
            break;

        case 19:
            t1 = (u16)(*p++);
            if (t1 == 0) {
                t2 = (u16)FUN_06040d8e(ctx);
            } else {
                t2 = (u16)FUN_06040e4c(ctx, (s16)t1);
            }
            cnt = (s32)t2 + 1;
            target = 0;
            while (cnt != 0) {
                target = (u16)FUN_060405ec(&p);
                cnt--;
            }
            p = msg_table + *(u32 *)(msg_table + ((u32)target << 2));
            break;

        case 20:
            t1 = (u16)FUN_060405ec(&p);
            if (*p++ != 0) {
                flags[t1 >> 3] |= (u8)(1 << (t1 & 7));
            } else {
                flags[t1 >> 3] &= (u8)~(1 << (t1 & 7));
            }
            break;

        case 21:
            t1 = (u16)FUN_060405ec(&p);
            target = (u16)FUN_060405ec(&p);
            if ((flags[t1 >> 3] & (1 << (t1 & 7))) != 0) {
                p = msg_table + *(u32 *)(msg_table + ((u32)target << 2));
            }
            break;

        case 22:
            t1 = (u16)FUN_060405ec(&p);
            target = (u16)FUN_060405ec(&p);
            if ((flags[t1 >> 3] & (1 << (t1 & 7))) == 0) {
                p = msg_table + *(u32 *)(msg_table + ((u32)target << 2));
            }
            break;

        case 23:
            t1 = (u16)(*p++);
            if (t1 == 0xFF) {
                FUN_0602c8ca(*(u32 *)0x060A6964);
            } else {
                t2 = (u16)(*p++);
                *(u32 *)0x060A6964 = FUN_0602c84c((s16)t1, (s16)t2, 7);
            }
            break;

        case 24:
            in_brace = 1;
            w = FUN_06040644(ctx, p);
            if (w > 0) {
                wrap_ptr = p + w;
            } else if (w == -1) {
                wrap_ptr = (u8 *)0;
            } else {
                if (ctx->f14 > 0) {
                    FUN_06040238((u8 *)ctx);
                }
                w = FUN_06040644(ctx, p);
                if (w > 0) {
                    wrap_ptr = p + w;
                } else {
                    wrap_ptr = (u8 *)0;
                }
            }
            break;

        default:
            break;
        }

        prev_ch = ch;
    }
}

/* @func 0x06040CCA DECOMPILED */
s8 FUN_06040cca(u8 *p, s8 a1)
{
    s32 v = a1;
    s8 g = G_060BFC49;
    s8 res;

    if (v == 0x7F) {
        res = g;
    } else if (v > -127) {
        res = a1;
    } else {
        res = (s8)(-g);
    }
    p[1] = (u8)res;
    return res;
}

/* @func 0x06040CEE DECOMPILED */
void FUN_06040cee(Obj06040cee *obj, s16 a, s16 b, s16 c)
{
    if (a) {
        obj->f18 = a;
        obj->f20 = a;
    }
    if (b)
        obj->f1a = b;
    if (c)
        obj->f1e = c;
}

/* @func 0x06040D1A DECOMPILED */
void FUN_06040d1a(void)
{
    s8 saved = G_060A6960;
    s32 i;
    s32 j;

    for (i = 4; i != 0; i--) {
        G_060A6960 = -1;

        for (j = 4; j != 0; j--)
            FUN_06005b24();

        G_060A6960 = saved;

        for (j = 4; j != 0; j--)
            FUN_06005b24();
    }
}

/* @func 0x06040D8E DECOMPILED */
s32 FUN_06040d8e(Win0604 *win)
{
    s32 sel;
    u16 pad;
    u16 *pad_ptr;
    Cursor0604 *cursor;

    sel = 0;
    *(s8 *)0x060A6960 = 1;
    *(s8 *)0x060A6961 = 0;
    cursor = (Cursor0604 *)0x060A695C;
    cursor->x = (s16)(win->f04 - 2);
    cursor->y = (s16)(win->f06 + win->f16 - 32);

    pad_ptr = (u16 *)0x060A13D2;
    for (;;) {
        pad = *pad_ptr;
        if ((pad & 1) != 0 || (pad & 2) != 0) {
            sel = 1 - sel;
            *(s8 *)0x060A6960 = (s8)(sel + 1);
            cursor->y = (s16)(win->f06 + win->f16 + (sel << 4) - 32);
            FUN_0602c84c(0, 15, 1);
        }

        FUN_06005b24();

        if (*(s8 *)0x060BFBB8 != 0 && *(u32 *)0x060A4928 != 0 && *(s8 *)0x060BFC49 == 0) {
            break;
        }
        if ((*pad_ptr & 0x70) != 0) {
            break;
        }
    }

    FUN_0602c84c(0, 3, 0);
    FUN_06040d1a();
    *(s8 *)0x060A6960 = -1;
    return sel;
}

/* @func 0x06040E4C DECOMPILED */
s32 FUN_06040e4c(Win0604 *win, s16 count)
{
    Cursor0604 *cursor;
    u16 *pad_ptr;
    s16 sel;
    s16 delta;

    *(s8 *)0x060A6960 = 1;
    *(s8 *)0x060A6961 = 0;

    cursor = (Cursor0604 *)0x060A695C;
    cursor->x = (s16)(win->f04 - 2);
    cursor->y = (s16)(win->f06 + win->f16 - (count << 4));

    sel = 0;
    if (*(s8 *)0x060A48FA != 0) {
        sel = *(s8 *)0x060BFC30;
    }

    pad_ptr = (u16 *)0x060A13D2;
    for (;;) {
        delta = 0;
        if ((*pad_ptr & 1) != 0) {
            delta = (s16)(delta - 1);
        }
        if ((*pad_ptr & 2) != 0) {
            delta = (s16)(delta + 1);
        }

        if (delta != 0) {
            sel = (s16)(sel + delta);
            if (sel < 0) {
                sel = (s16)(sel + count);
            }
            if (sel >= count) {
                sel = 0;
            }
            FUN_0602c84c(0, 15, 1);
        }

        if (*(s8 *)0x060A48FA != 0) {
            *(s8 *)0x060BFC30 = (s8)sel;
            FUN_060190e0();
            FUN_06030a0c(sel);
        }

        cursor->y = (s16)(win->f06 + win->f16 - ((count - sel) << 4));
        FUN_06005b24();

        if (*(s8 *)0x060BFBB8 != 0 &&
            *(u32 *)0x060A4928 != 0 &&
            *(s8 *)0x060BFC49 == 0) {
            break;
        }
        if ((*pad_ptr & 112) != 0) {
            break;
        }
    }

    FUN_0602c84c(0, 3, 0);
    FUN_06040d1a();
    *(s8 *)0x060A6960 = -1;
    return (s32)sel;
}
