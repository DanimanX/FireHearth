/* Translation unit tu_0603c72c (0x0603C72C..0x0603C91C, 496 bytes) */
#include "sh2.h"

extern void FUN_0601d0b8(s32 a, s32 b);
extern void FUN_0601d138(s32 a, s32 b);
extern void FUN_0601cfcc(s32 a);
extern void FUN_0602c84c(s32 a, s32 b, s32 c);
extern void FUN_06041974(s32 a);
extern s16  FUN_06027f50(s16 a);

#define G_060BFC33 (*(s8 *)0x060BFC33)
#define G_060A4D0D (*(u8 *)0x060A4D0D)
#define G_060A4D02 (*(s16 *)0x060A4D02)
#define G_25A00483 (*(u8 *)0x25A00483)

#define G_060BFC34 ((u8 *)0x060BFC34)
#define G_060BFC3B (*(u8 *)0x060BFC3B)
#define G_060BFC4A ((u8 *)0x060BFC4A)
#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_060A4CF4 (*(s16 *)0x060A4CF4)
#define G_060A4CF8 (*(s16 *)0x060A4CF8)
#define G_060A4CF9 (*(s8  *)0x060A4CF9)
#define G_060A4D1C (*(u8  *)0x060A4D1C)
#define G_060A4D28 (*(u8  *)0x060A4D28)

/* ROM 0x0603C72C */
/* @func 0x0603C72C DECOMPILED */
void FUN_0603c72c(s32 flag)
{
    if (flag != 0) {
        if (G_060A4D02 == 3) {
            G_060BFC33 = 0;
            G_060A4D0D = 0;
        } else {
            G_060BFC33 = -128;
            G_060A4D0D = 1;
        }
    }
    G_25A00483 = G_060BFC33;
}

/* ROM 0x0603C754 */
/* @func 0x0603C754 DECOMPILED */
void FUN_0603c754(s16 opt)
{
    u8 *rec;
    u8 *slot;
    s32 i;

    if (G_060BFC34[opt] == 0) {
        return;
    }

    rec = G_060BFC4A + (s8)(G_060A4CF9 * 10);

    switch (opt) {
    case 0:
        for (i = 0; i < 3; i++) {
            FUN_0601d0b8(50, i);
            FUN_0601d138(50, i);
            FUN_0601cfcc(i);
        }
        FUN_0601d0b8(0, G_060A4CF8);
        G_060BFC34[0] = 0;
        FUN_0602c84c(0, 2, 1);
        break;

    case 7:
        for (i = 0; i < 3; i++) {
            slot = G_060BFC4A + (s8)(i * 10);
            if (slot[8] == 0) {
                FUN_0601d138(50, i);
            }
        }
        FUN_0601d138(0, G_060A4CF8);
        G_060BFC3B = 0;
        FUN_0602c84c(0, 2, 1);
        break;

    case 12:
        if (G_060BFC34[12] == 2) {
            G_060BFC34[12] = 1;
        } else {
            G_060BFC34[12] = 2;
        }
        break;

    case 13:
        if (FUN_06027f50(G_060BFBCC) == 1) {
            G_060A4D28 = 1;
            FUN_06041974(6);
            G_060A4CF4 = 2;
            FUN_0602c84c(0, 3, 0);
        }
        break;

    case 6:
        if (rec[8] == 0) {
            G_060A4D1C = 2;
            FUN_06041974(6);
            G_060A4CF4 = 2;
        } else {
            FUN_0602c84c(0, 26, 0);
        }
        break;

    case 4:
        if (rec[8] == 0) {
            G_060A4D1C = 3;
            FUN_06041974(6);
            G_060A4CF4 = 2;
        } else {
            FUN_0602c84c(0, 26, 0);
        }
        break;

    case 5:
    case 11:
    default:
        break;
    }
}
