/* Translation unit tu_0603d93c (0x0603D93C..0x0603DF90, 1620 bytes) */
#include "sh2.h"

typedef union {
    s16 y[2][3];
    s32 raw[3];
} Struct12;

extern void FUN_0603bdbc(s32 x, s32 y, s32 code);
extern void FUN_060b0514(s32 prio, u16 dir, u16 draw_mode, u16 color,
                         u16 char_no, const s16 *xy, u16 gour_tbl_no);
extern s32  FUN_0601dbae(u32 code);

/* @func 0x0603D93C DECOMPILED */
void FUN_0603d93c(s32 x, s32 y)
{
    Struct12 tbl;

    tbl = *(const Struct12 *)0x060A9494;

    FUN_0603bdbc(x, y + tbl.y[*(s8 *)0x060A4D0B][0], 14 + 57);
    FUN_0603bdbc(x, y + tbl.y[*(s8 *)0x060A4D0B][1], 14 + 58);
    FUN_0603bdbc(x + 72, y + tbl.y[*(s8 *)0x060A4D0B][1], 14 + 59);
    FUN_0603bdbc(x, y + tbl.y[*(s8 *)0x060A4D0B][2], 14 + 60);
}

/* @func 0x0603D9F2 DECOMPILED */
void FUN_0603d9f2(void)
{
    s32 i;
    s32 extra;
    s32 x;
    s32 y;

    for (i = 0; i < 14; i++) {
        if (((u8 *)0x060BFC34)[i] != 0) {
            if (i < 7) {
                if (i >= 1 && i <= 3 && ((u8 *)0x060BFC34)[i] == 2) {
                    extra = 13;
                } else {
                    extra = 0;
                }
                x = (s32)*(s16 *)0x060A4D52 + (i << 5) + 16;
                y = (s32)*(s16 *)0x060A4D54 + 16;
            } else {
                if (i == 12 && ((u8 *)0x060BFC34)[i] == 2) {
                    extra = 5;
                } else {
                    extra = 0;
                }
                x = (s32)*(s16 *)0x060A4D52 + ((i - 7) << 5) + 16;
                y = (s32)*(s16 *)0x060A4D54 + 48;
            }

            FUN_0603bdbc(x, y, i + extra + 39);
        }
    }
}

/* @func 0x0603DCB8 DECOMPILED */
void FUN_0603dcb8(void)
{
    s32 i;
    s16 xy[2];

    for (i = 0; i < 7; i++) {
        if (((u8 *)0x060BFC42)[i] > 0) {
            u16 cnt;
            s32 x_off = i << 5;

            FUN_0603bdbc((s32)*(s16 *)0x060A4D56 + x_off + 16,
                         (s32)*(s16 *)0x060A4D58 + 16, 60 + i);
            cnt = ((u8 *)0x060BFC42)[i];
            xy[0] = (s16)(*(s16 *)0x060A4D56 + (s16)x_off + 32);
            xy[1] = (s16)(*(s16 *)0x060A4D58 + 32);
            FUN_060b0514(959, 0, 128, 0xFFFFU,
                         (u16)(*(s16 *)0x060A48EC + cnt + 34), xy, 0xFFFFU);
        }
    }
}

/* @func 0x0603DF06 DECOMPILED */
void FUN_0603df06(void)
{
    if (FUN_0601dbae(0x011B) == 1) {
        FUN_0603bdbc((s32)*(s16 *)0x060A4D5A + 8, (s32)*(s16 *)0x060A4D5C + 16, 57);
    }

    if (FUN_0601dbae(111) == 1) {
        FUN_0603bdbc((s32)*(s16 *)0x060A4D5A + 8, (s32)*(s16 *)0x060A4D5C + 56, 58);
    }

    if (FUN_0601dbae(258) == 1) {
        FUN_0603bdbc((s32)*(s16 *)0x060A4D5A + 8, (s32)*(s16 *)0x060A4D5C + 96, 59);
    }
}
