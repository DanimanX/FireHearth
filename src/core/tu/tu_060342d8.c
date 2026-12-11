/* Translation unit tu_060342d8 (0x060342D8..0x06034846) */
#include "sh2.h"

extern void FUN_060afb14(s32 a0);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);
extern void FUN_060b0514(s32 a0, s32 a1, s32 a2, u32 a3,
                         s32 sprite_id, s16 *pos, u32 a6);

#define G_SCROLL_42E (*(u16 *)0x0607442E)
#define G_TRACE_430  (*(u16 *)0x06074430)
#define G_LOG_IDX    (*(u8 *)0x0607AF8C)
#define G_LOG_BUF    ((u32 *)0x060A6CE8)

#define G_SEL_9D0    (*(s16 *)0x060A49D0)
#define G_CUR_9D2    (*(s16 *)0x060A49D2)
#define G_X_9D4      (*(s16 *)0x060A49D4)
#define G_Y_9D6      (*(s16 *)0x060A49D6)
#define G_X_9D8      (*(s16 *)0x060A49D8)
#define G_Y_9DA      (*(s16 *)0x060A49DA)
#define G_LIST_9FC   ((s8 *)0x060A49FC)
#define G_LIST_A02   ((s8 *)0x060A4A02)
#define G_TBL_A60    ((s8 *)0x060A4A60)
#define G_ARROW_UP   (*(s16 *)0x060A4B26)
#define G_ARROW_DN   (*(s16 *)0x060A4B28)

struct pos_4 {
    s16 p[2];
};

struct ytbl_6 {
    s16 y[3];
};

struct buf_82 {
    u8 b[82];
};

/* @func 0x060342D8 DECOMPILED */
void FUN_060342d8(s32 mode)
{
    struct pos_4 pos;
    struct ytbl_6 y_tbl;
    struct buf_82 buf;
    u16 i;
    u8 log_idx;
    s8 entry;
    s32 sprite_id;

    pos = *(const struct pos_4 *)0x060A8DD8;
    y_tbl = *(const struct ytbl_6 *)0x060A8DDC;
    buf = *(const struct buf_82 *)0x060A8DE2;

    G_TRACE_430 = 0x0606;
    log_idx = G_LOG_IDX;
    G_LOG_IDX = (u8)(log_idx + 1);
    G_LOG_BUF[log_idx] = 0x00020606UL;
    log_idx = G_LOG_IDX;
    G_LOG_IDX = (u8)(log_idx + 1);
    G_LOG_BUF[log_idx] = 0x00020607UL;

    FUN_060afb14(0);

    pos.p[0] = 0;
    pos.p[1] = 0;
    FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL, 36, pos.p, 0x0000FFFFUL);

    switch (mode) {
    case 0:
        pos.p[0] = G_X_9D4;
        pos.p[1] = G_Y_9D6;
        FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL, 0, pos.p, 0x0000FFFFUL);
        break;

    case 1:
        pos.p[0] = G_X_9D4;
        pos.p[1] = G_Y_9D6;
        FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL, 0, pos.p, 0x0000FFFFUL);

        pos.p[0] = 32;
        pos.p[1] = y_tbl.y[G_SEL_9D0];
        FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL, 35, pos.p, 0x0000FFFFUL);
        break;

    case 2:
        pos.p[0] = G_X_9D8;
        pos.p[1] = G_Y_9DA;
        FUN_060b0514(0x03BF, 0, 0x0080, 0x0000FFFFUL, 1, pos.p, 0x0000FFFFUL);
        break;

    case 3:
        pos.p[0] = G_X_9D8;
        pos.p[1] = G_Y_9DA;
        FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL, 1, pos.p, 0x0000FFFFUL);

        pos.p[0] = 32;
        pos.p[1] = (s16)((G_CUR_9D2 << 4) + G_Y_9DA + 16);
        FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL, 35, pos.p, 0x0000FFFFUL);

        for (i = 0; i < 6; i++) {
            pos.p[0] = 52;
            pos.p[1] = (s16)((i << 4) + 32);
            entry = G_LIST_9FC[(u32)i + (u32)G_SCROLL_42E];
            if (entry != -1) {
                sprite_id = (s32)buf.b[G_TBL_A60[(s32)entry * 2]];
            } else {
                sprite_id = (s32)buf.b[0];
            }
            FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL,
                         sprite_id, pos.p, 0x0000FFFFUL);
        }

        pos.p[0] = (s16)(G_X_9D8 + 272);
        if (G_SCROLL_42E < 92 && G_LIST_A02[G_SCROLL_42E] != -1) {
            pos.p[1] = (s16)(G_Y_9DA + 112);
            FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL,
                         (s32)G_ARROW_DN, pos.p, 0x0000FFFFUL);
        }
        if (G_SCROLL_42E > 0) {
            pos.p[1] = G_Y_9DA;
            FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL,
                         (s32)G_ARROW_UP, pos.p, 0x0000FFFFUL);
        }
        break;

    default:
        break;
    }

    FUN_060afbd8();
    FUN_060aeb48();

    G_TRACE_430 = 0x064E;
    log_idx = G_LOG_IDX;
    G_LOG_IDX = (u8)(log_idx + 1);
    G_LOG_BUF[log_idx] = 0x0002064EUL;
}

/* @func 0x06034798 DECOMPILED */
void FUN_06034798(void)
{
    u8 idx;

    G_TRACE_430 = 0x0656;
    idx = G_LOG_IDX;
    G_LOG_IDX = (u8)(idx + 1);
    G_LOG_BUF[idx] = 0x00020656UL;

    if ((*(u16 *)0x060A13D2 & 8) != 0) {
        s16 v = (s16)(*(u16 *)0x060A49EC - 1);

        *(u16 *)0x060A49EC = (u16)v;
        if (v < 0) {
            *(u16 *)0x060A49EC = 11;
            return;
        }
    }

    if ((*(u16 *)0x060A13D2 & 4) != 0) {
        s16 v = (s16)(*(u16 *)0x060A49EC + 1);

        *(u16 *)0x060A49EC = (u16)v;
        if (v > 11) {
            *(u16 *)0x060A49EC = 0;
            return;
        }
    }

    G_TRACE_430 = 0x0664;
    idx = G_LOG_IDX;
    G_LOG_IDX = (u8)(idx + 1);
    G_LOG_BUF[idx] = 0x00020664UL;
}
