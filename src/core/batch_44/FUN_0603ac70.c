/* ROM 0x0603AC70 */
// @func 0x0603AC70 DECOMPILED
#include "sh2.h"

extern void FUN_0602c84c(s32 a, s32 b, s32 c);
extern void FUN_06041974(s32 a);
extern void FUN_060311ac(s16 a);
extern void FUN_0603eab2(void);
extern void FUN_0603c754(s16 a);
extern void FUN_0603c622(void);
extern void FUN_0603c72c(s32 a);
extern void FUN_0603c686(void);
extern void FUN_0603c64c(void);

#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4)
#define G_060A4CF6 (*(volatile u16 *)0x060A4CF6)
#define G_060A4CF9 (*(volatile s8  *)0x060A4CF9)
#define G_060A4CFA (*(volatile s16 *)0x060A4CFA)
#define G_060A4CFB (*(volatile s8  *)0x060A4CFB)
#define G_060A4CFC (*(volatile s16 *)0x060A4CFC)
#define G_060A4CFE (*(volatile s16 *)0x060A4CFE)
#define G_060A4D02 (*(volatile s16 *)0x060A4D02)
#define G_060A4D04 (*(volatile s16 *)0x060A4D04)
#define G_060A4D08 (*(volatile u16 *)0x060A4D08)
#define G_060A4D1C (*(volatile u8  *)0x060A4D1C)
#define G_060A4D24 (*(volatile u32 *)0x060A4D24)
#define G_0607442E (*(volatile u16 *)0x0607442E)
#define G_060BFC34 ((volatile u8 *)0x060BFC34)
#define G_060BFC4A ((volatile u8 *)0x060BFC4A)

void FUN_0603ac70(void)
{
    s32 skip_sfx;
    s16 opt;
    s16 val;
    s8 off;
    volatile u8 *rec;

    skip_sfx = 0;
    opt = G_060A4CFC;

    switch (G_060A4CF6) {
    case 0:
        val = G_060A4CFA;
        if (val == 0 || val == 9 || val == 10 || val == 11) {
            skip_sfx = 1;
        }
        break;
    case 2:
        skip_sfx = 1;
        break;
    case 3:
        switch (opt) {
        case 1:
        case 2:
        case 3:
        case 8:
        case 9:
        case 10:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
            skip_sfx = 1;
            break;
        default:
            if (G_060BFC34[opt] == 0) {
                skip_sfx = 1;
            }
            break;
        }
        break;
    default:
        break;
    }

    if (skip_sfx == 0) {
        FUN_0602c84c(0, 3, 0);
    }

    switch (G_060A4CF6) {
    case 0:
        off = (s8)(G_060A4CF9 * 10);
        rec = G_060BFC4A + off;
        switch ((u16)G_060A4CFA) {
        case 1:
        case 2:
        case 3:
            rec[7] = (u8)(G_060A4CFB - 1);
            break;
        case 4:
        case 6:
        case 8:
            G_060A4CF4 = 8;
            break;
        case 5:
            if (rec[8] == 0) {
                G_060A4D1C = 1;
                FUN_06041974(6);
                G_060A4CF4 = 2;
            } else {
                FUN_0602c84c(0, 26, 0);
            }
            break;
        case 7:
            if (rec[8] == 0) {
                G_060A4D24 = 1;
                FUN_06041974(6);
                G_060A4CF4 = 2;
            } else {
                FUN_0602c84c(0, 26, 0);
            }
            break;
        default:
            break;
        }
        break;
    case 1:
        FUN_060311ac(G_060A4CFE);
        G_060A4CF4 = 15;
        G_0607442E = 0;
        break;
    case 2:
        FUN_0603eab2();
        break;
    case 3:
        FUN_0603c754(G_060A4CFC);
        break;
    case 4:
        val = G_060A4D02;
        if (val == 5) {
            G_060A4CF4 = 24;
        } else if (val >= 0 && val <= 2) {
            FUN_0603c622();
        } else {
            FUN_0603c72c(1);
        }
        break;
    case 5:
        if (G_060A4D04 == 0) {
            FUN_0603c686();
        } else {
            FUN_0603c64c();
        }
        break;
    default:
        break;
    }

    G_060A4D08 = 0;
}
