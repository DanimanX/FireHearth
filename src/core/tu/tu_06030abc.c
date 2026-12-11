/* Translation unit tu_06030abc (0x06030ABC..0x06030CEC, 560 bytes) */
#include "sh2.h"

typedef struct {
    s8 dur;
    s8 frame;
} AnimEntry_06030abc;

extern void FUN_06030d8a(s32 x, s32 y, s32 tile);
extern void FUN_06030dd4(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);

#define G_TBL_1   ((AnimEntry_06030abc *)0x0606C988)
#define G_TBL_2   ((AnimEntry_06030abc *)0x0606C9A6)
#define G_TBL_3   ((AnimEntry_06030abc *)0x0606C9B6)
#define G_TIMER_1 (*(s16 *)0x0606C9C2)
#define G_IDX_1   (*(s16 *)0x0606C9C4)
#define G_TIMER_2 (*(s16 *)0x0606C9C6)
#define G_IDX_2   (*(s16 *)0x0606C9C8)
#define G_TIMER_3 (*(s16 *)0x0606C9CA)
#define G_IDX_3   (*(s16 *)0x0606C9CC)

/* @func 0x06030ABC DECOMPILED */
void FUN_06030abc(void)
{
    s8 frame;

    if (++G_TIMER_1 > G_TBL_1[G_IDX_1].dur) {
        if (++G_IDX_1 > 14) {
            G_IDX_1 = 0;
        }
        G_TIMER_1 = 0;
    }
    FUN_06030d8a(0, 1, G_TBL_1[G_IDX_1].frame + 44);

    if (++G_TIMER_2 > G_TBL_2[G_IDX_2].dur) {
        if (++G_IDX_2 > 7) {
            G_IDX_2 = 0;
        }
        G_TIMER_2 = 0;
    }
    frame = G_TBL_2[G_IDX_2].frame;
    if (frame > 0) {
        FUN_06030d8a(-1, -2, frame + 59);
    }

    if (++G_TIMER_3 > G_TBL_3[G_IDX_3].dur) {
        if (++G_IDX_3 > 5) {
            G_IDX_3 = 0;
        }
        G_TIMER_3 = 0;
    }
    frame = G_TBL_3[G_IDX_3].frame;
    if (frame > 0) {
        FUN_06030d8a(8, 5, frame + 60);
    }
}

/* @func 0x06030B98 DECOMPILED */
void FUN_06030b98(s16 val)
{
    s16 i;

    for (i = 0; i < 3; i++) {
        FUN_06030d8a(32 - i * 8, 4, (val % 10) + 34);
        val = (s16)(val / 10);
    }
}

/* @func 0x06030C1E DECOMPILED */
void FUN_06030c1e(s16 arg0, s16 arg1)
{
    s16 i;
    s16 q;

    if (arg0 > 0) {
        FUN_06030dd4(0, -12, 6, -1, arg0, 9);
    }

    q = (s16)(arg1 / 4);
    for (i = 0; i < q; i++) {
        FUN_06030d8a((i * 32) / 2, -12, 11);
    }

    for (i = (s16)(q * 4); i < arg1; i++) {
        FUN_06030d8a((i * 8) / 2, -12, 10);
    }
}
