/* ROM 0x060342D8 */
// @func 0x060342D8 DECOMPILED
#include "sh2.h"

/* Renders a menu / scrollable list UI screen according to `mode` (0..3)
 * using VDP1 sprite draw calls (FUN_060b0514) and logs execution markers. */
extern void FUN_060afb14(s32 a0);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);
extern void FUN_060b0514(s32 a0, s32 a1, s32 a2, u32 a3,
                         s32 sprite_id, s16 *pos, u32 a6);

#define G_SCROLL_42E (*(volatile u16 *)0x0607442E)
#define G_TRACE_430  (*(volatile u16 *)0x06074430)
#define G_LOG_IDX    (*(volatile u8 *)0x0607AF8C)
#define G_LOG_BUF    ((volatile u32 *)0x060A6CE8)

#define G_SEL_9D0    (*(volatile s16 *)0x060A49D0)
#define G_CUR_9D2    (*(volatile s16 *)0x060A49D2)
#define G_X_9D4      (*(volatile s16 *)0x060A49D4)
#define G_Y_9D6      (*(volatile s16 *)0x060A49D6)
#define G_X_9D8      (*(volatile s16 *)0x060A49D8)
#define G_Y_9DA      (*(volatile s16 *)0x060A49DA)
#define G_LIST_9FC   ((volatile s8 *)0x060A49FC)
#define G_LIST_A02   ((volatile s8 *)0x060A4A02)
#define G_TBL_A60    ((volatile s8 *)0x060A4A60)
#define G_ARROW_UP   (*(volatile s16 *)0x060A4B26)
#define G_ARROW_DN   (*(volatile s16 *)0x060A4B28)

#define INIT_YTBL    ((const s16 *)0x060A8DD8)
#define INIT_BUF     ((const u8 *)0x060A8DE2)

void FUN_060342d8(s32 mode)
{
    s16 y_tbl[2];
    u8 buf[82];
    s16 pos[2];
    u16 i;
    u8 log_idx;
    s8 entry;
    s32 sprite_id;

    y_tbl[0] = INIT_YTBL[0];
    y_tbl[1] = INIT_YTBL[1];
    for (i = 0; i < 82; i++) {
        buf[i] = INIT_BUF[i];
    }

    G_TRACE_430 = 0x0606;
    log_idx = G_LOG_IDX;
    G_LOG_IDX = (u8)(log_idx + 1);
    G_LOG_BUF[log_idx] = 0x00020606UL;
    log_idx = G_LOG_IDX;
    G_LOG_IDX = (u8)(log_idx + 1);
    G_LOG_BUF[log_idx] = 0x00020607UL;

    FUN_060afb14(0);

    pos[0] = 0;
    pos[1] = 0;
    FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL, 36, pos, 0x0000FFFFUL);

    switch (mode) {
    case 0:
        pos[0] = G_X_9D4;
        pos[1] = G_Y_9D6;
        FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL, 0, pos, 0x0000FFFFUL);
        break;

    case 1:
        pos[0] = G_X_9D4;
        pos[1] = G_Y_9D6;
        FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL, 0, pos, 0x0000FFFFUL);

        pos[0] = 32;
        pos[1] = y_tbl[G_SEL_9D0];
        FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL, 35, pos, 0x0000FFFFUL);
        break;

    case 2:
        pos[0] = G_X_9D8;
        pos[1] = G_Y_9DA;
        FUN_060b0514(0x03BF, 0, 0x0080, 0x0000FFFFUL, 1, pos, 0x0000FFFFUL);
        break;

    case 3:
        pos[0] = G_X_9D8;
        pos[1] = G_Y_9DA;
        FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL, 1, pos, 0x0000FFFFUL);

        pos[0] = 32;
        pos[1] = (s16)((G_CUR_9D2 << 4) + G_Y_9DA + 16);
        FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL, 35, pos, 0x0000FFFFUL);

        for (i = 0; i < 6; i++) {
            pos[0] = 52;
            pos[1] = (s16)((i << 4) + 32);
            entry = G_LIST_9FC[(u32)i + (u32)G_SCROLL_42E];
            if (entry != -1) {
                sprite_id = (s32)buf[G_TBL_A60[(s32)entry * 2]];
            } else {
                sprite_id = (s32)buf[0];
            }
            FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL,
                         sprite_id, pos, 0x0000FFFFUL);
        }

        pos[0] = (s16)(G_X_9D8 + 272);
        if (G_SCROLL_42E < 92 && G_LIST_A02[G_SCROLL_42E] != -1) {
            pos[1] = (s16)(G_Y_9DA + 112);
            FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL,
                         (s32)G_ARROW_DN, pos, 0x0000FFFFUL);
        }
        if (G_SCROLL_42E > 0) {
            pos[1] = G_Y_9DA;
            FUN_060b0514(0x03BF, 0, 0x00A0, 0x0000FFFFUL,
                         (s32)G_ARROW_UP, pos, 0x0000FFFFUL);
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
