/* Translation unit tu_0603c3cc (0x0603C3CC..0x0603C60C, 576 bytes) */
#include "sh2.h"

extern void FUN_06041938(s32 a, s32 b);
extern void FUN_06041974(s32 a);
extern s32 FUN_0601dbae(s32 a);

typedef struct {
    u8 b[6];
} Bytes6_0603c450;

typedef struct {
    s8 b[14];
} Bytes14_0603c48e;

/* @func 0x0603C3CC DECOMPILED */
void FUN_0603c3cc(void)
{
    u8 r;
    s8 *base = (s8 *)0x060A4CF8;
    s32 b3 = base[1] * 3;

    switch (*(s16 *)0x060A4CFA) {
    case 0:  r = (u8)(base[1] + 9); break;
    case 1:  r = (u8)b3;            break;
    case 2:  r = (u8)(b3 + 1);      break;
    case 3:  r = (u8)(b3 + 2);      break;
    case 4:  r = 15; break;
    case 5:  r = 16; break;
    case 6:  r = 18; break;
    case 7:  r = 17; break;
    case 8:  r = 19; break;
    case 9:  r = 12; break;
    case 10: r = 13; break;
    case 11: r = 14; break;
    default: r = 0;  break;
    }

    FUN_06041938(6, r);
}

/* @func 0x0603C450 DECOMPILED */
void FUN_0603c450(s16 idx)
{
    Bytes6_0603c450 tbl;

    tbl = *(Bytes6_0603c450 *)0x060A9458;
    FUN_06041938(6, tbl.b[idx]);
}

/* @func 0x0603C48E DECOMPILED */
void FUN_0603c48e(void)
{
    Bytes14_0603c48e tbl;
    s16 idx;
    s8 result;
    s32 found;
    s8 *p;

    tbl = *(Bytes14_0603c48e *)0x060A945E;
    idx = *(s16 *)0x060A4CFC;

    if (idx >= 14) {
        switch (idx) {
        case 14:
            found = 0;
            for (p = (s8 *)0x060BFC42; p < (s8 *)0x060BFC42 + 7; p++) {
                if (*p != 0) {
                    found = -1;
                }
            }
            if (found != 0) {
                result = 46;
            } else {
                result = -1;
            }
            break;
        case 15:
            if (FUN_0601dbae(0x011B) == 1) {
                result = 47;
            } else {
                result = -1;
            }
            break;
        case 16:
            if (FUN_0601dbae(111) == 1) {
                result = 48;
            } else {
                result = -1;
            }
            break;
        case 17:
            if (FUN_0601dbae(0x0102) == 1) {
                result = 49;
            } else {
                result = -1;
            }
            break;
        default:
            result = -1;
            break;
        }
    } else {
        u8 st = ((u8 *)0x060BFC34)[idx];
        if (st == 2) {
            if (idx == 12) {
                result = 54;
            } else {
                result = 50;
            }
        } else if (st == 1) {
            result = tbl.b[idx];
        } else {
            result = -1;
        }
    }

    if (*(s16 *)0x060A4CFC == 4) {
        switch (*(u8 *)0x060BFC38) {
        case 0: result = -1; break;
        case 1: result = 36; break;
        case 2: result = 51; break;
        case 3: result = 52; break;
        case 4: result = 53; break;
        }
    }

    if (result < 0) {
        FUN_06041974(6);
    } else {
        FUN_06041938(6, result);
    }
}
