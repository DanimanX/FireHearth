/* ROM 0x06040710 */
// @func 0x06040710 DECOMPILED
#include "sh2.h"

extern void FUN_06040010(u8 *ctx);
extern void FUN_060400b2(u8 *ctx, s8 arg);
extern void FUN_0604010a(u8 *ctx);
extern void FUN_06040144(u8 *ctx, u32 arg);
extern void FUN_06040238(u8 *ctx);
extern void FUN_0604029c(u8 *ctx, u32 ch, s16 x, s16 y);
extern void FUN_060403cc(u8 *ctx, u32 ch, s16 x, s16 y, s32 arg4);
extern void FUN_06040562(u8 *ctx);
extern s16  FUN_060405ec(u8 **pp);
extern s16  FUN_06040644(u8 *ctx, u8 *p);
extern void FUN_06040cca(u8 *ctx, s8 arg);
extern void FUN_06040cee(u8 *ctx, s32 a, s32 b, s32 c);
extern u16  FUN_06040d8e(u8 *ctx);
extern u16  FUN_06040e4c(u8 *ctx, s16 count);
extern void FUN_0604104c(void *res, u32 slot, u32 sub, u8 *str);
extern void FUN_060410e8(u32 idx);
extern void FUN_06041174(void);
extern void FUN_06005b24(void);
extern void FUN_0602d184(u16 id, s32 vol, s32 arg2);
extern u32  FUN_0602c84c(s16 bank, s16 id, s32 ch);
extern void FUN_0602c8ca(u32 handle);

void FUN_06040710(u8 *ctx, s16 msg_id)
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

    msg_table = *(u8 **)(ctx + 196);
    msg_table += *(u32 *)msg_table;
    p = msg_table + *(u32 *)(msg_table + ((s32)msg_id << 2));

    *(u8 *)0x0607A87D = 0;

    while (*(s8 *)0x060A48F9 == 0 && *(s8 *)(ctx + 3) == 0 && (ch = *p++) != 0) {
        if (in_brace != 0) {
            if (ch == 125) {
                in_brace = 0;
                if (prev_ch != 32 && *(s16 *)(ctx + 20) > 0) {
                    FUN_060403cc(ctx, 32, *(s16 *)(ctx + 24), *(s16 *)(ctx + 26), 0);
                }
                continue;
            }
            FUN_060403cc(ctx, (u32)ch, *(s16 *)(ctx + 24), *(s16 *)(ctx + 26), 0);
            if (p == wrap_ptr) {
                if (*(s16 *)(ctx + 20) > 0) {
                    FUN_06040238(ctx);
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
            FUN_0604029c(ctx, (u32)ch, *(s16 *)(ctx + 24), *(s16 *)(ctx + 26));
            continue;
        }

        if (ch >= 28) {
            FUN_0604029c(ctx,
                         (((u32)ch - 27) << 8) + (u32)(*p++),
                         *(s16 *)(ctx + 24), *(s16 *)(ctx + 26));
            continue;
        }

        switch (ch) {
        case 1:
            FUN_06040010(ctx);
            break;

        case 2:
            FUN_06040562(ctx);
            break;

        case 3:
            FUN_06040cca(ctx, (s8)(*p++));
            break;

        case 4:
            FUN_060400b2(ctx, (s8)(*p++));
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
            FUN_06040144(ctx, (u32)(*p++));
            break;

        case 8:
        case 9:
            break;

        case 10:
            FUN_06040238(ctx);
            break;

        case 11:
            t1 = (u16)FUN_060405ec(&p);
            t2 = (u16)FUN_060405ec(&p);
            *(s16 *)(ctx + 20) = (s16)t1;
            *(s16 *)(ctx + 22) = (s16)t2;
            *(u8 *)0x0607A87D = 0;
            break;

        case 12:
            FUN_0604010a(ctx);
            break;

        case 13:
            t1 = (u16)(*p++);
            t2 = (u16)(*p++);
            FUN_06040cee(ctx, (s32)t1 + 1, (s32)t2 + 1, 0);
            break;

        case 14:
            *(u16 *)(ctx + 32) = (u16)((u32)(*p++) + 1);
            break;

        case 15:
            FUN_06040cee(ctx, 0, 0, (s32)(*p++) + 1);
            break;

        case 16:
            saved = *(u16 *)(ctx + 32);
            *(u16 *)(ctx + 32) = (u16)((s32)saved / 3);
            FUN_0604029c(ctx, 32, *(s16 *)(ctx + 24), *(s16 *)(ctx + 26));
            *(u16 *)(ctx + 32) = saved;
            break;

        case 17:
            t1 = (u16)(*p++);
            if (t1 == 0xFF) {
                FUN_06041174();
            } else if (t1 >= 6) {
                FUN_060410e8((u32)t1 - 6);
            } else {
                t2 = (u16)(*p++);
                FUN_0604104c(*(void **)(ctx + 196), (u32)t1, (u32)t2, p);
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
                t2 = FUN_06040d8e(ctx);
            } else {
                t2 = FUN_06040e4c(ctx, (s16)t1);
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
                if (*(s16 *)(ctx + 20) > 0) {
                    FUN_06040238(ctx);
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
