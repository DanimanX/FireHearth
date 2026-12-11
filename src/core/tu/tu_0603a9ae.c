/* Translation unit tu_0603a9ae (0x0603A9AE..0x0603B098) */
#include "sh2.h"

extern void FUN_0602c84c(s32 arg0, s32 arg1, s32 arg2);
extern void FUN_06041974(s32 id);
extern void FUN_0603b2f6(s32 dir);
extern void FUN_0603b89a(s32 dir);
extern void FUN_0603b98c(s32 dir);
extern void FUN_0603b804(s32 dir);
extern void FUN_060311ac(s16 a);
extern void FUN_0603eab2(void);
extern void FUN_0603c754(s16 a);
extern void FUN_0603c622(void);
extern void FUN_0603c72c(s32 a);
extern void FUN_0603c686(void);
extern void FUN_0603c64c(void);
extern void FUN_06007ac8(s32 slot, s32 count, void *data);

#define CALL_0603BB1A ((void (*)(s32))0x0603BB1A)
#define CALL_0603BC0A ((void (*)(s32))0x0603BC0A)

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

void FUN_0603ac70(void);
void FUN_0603ae7c(void);

/* @func 0x0603A9AE DECOMPILED */
void FUN_0603a9ae(void)
{
    u16 mask;
    u16 trig;
    u16 held;
    s32 dir;
    s8 idx;
    s32 i;
    s16 stage;
    s16 sel;
    u16 pad;

    mask = (u16)(0x00FFU | *(u16 *)0x060BFBC8 | *(u16 *)0x060BFBCA);
    trig = (u16)(*(u16 *)0x060A13D2 & mask);
    held = (u16)(*(u16 *)0x060A13D0 & mask);
    dir = 0;

    if (trig != 0) {
        *(u16 *)0x060A4D06 = 0;
    } else if (held != 0) {
        *(u16 *)0x060A4D06 = (u16)(*(u16 *)0x060A4D06 + 1U);
        if (*(u16 *)0x060A4D06 >= 30U) {
            trig = held;
            *(u16 *)0x060A4D06 = 24;
        }
    }

    if ((*(u16 *)0x060A13D2 & 0x0080U) != 0) {
        idx = *(s8 *)0x060A4CF9;
        if (*(s8 *)(0x060BFC52 + (s32)(s8)(idx * 10)) != 0) {
            FUN_0602c84c(0, 26, 0);
        } else {
            FUN_06041974(6);
            for (i = 0; i < 6; i++) {
                FUN_06041974(i);
            }
            *(u16 *)0x060A4CF4 = 2;
        }
    }

    stage = *(s16 *)0x060BFBCC;
    if (stage != 1 && stage != 51 && stage != 42) {
        if ((*(u16 *)0x060A13D2 & *(u16 *)0x060BFBCA) != 0 &&
            *(s16 *)0x060A4CF6 == 0) {
            sel = *(s16 *)0x060A4CFA;
            if (sel >= 0 && sel <= 3) {
                FUN_06041974(6);
            }
            *(u16 *)0x060A4CF4 = 9;
            FUN_0602c84c(0, 4, 0);
        }
        if ((*(u16 *)0x060A13D2 & *(u16 *)0x060BFBC8) != 0 &&
            *(s16 *)0x060A4CF6 == 0) {
            sel = *(s16 *)0x060A4CFA;
            if (sel >= 0 && sel <= 3) {
                FUN_06041974(6);
            }
            *(u16 *)0x060A4CF4 = 11;
            FUN_0602c84c(0, 4, 0);
        }
    }

    pad = *(u16 *)0x060A13D2;
    if ((pad & 0x0040U) != 0 || (pad & 0x0020U) != 0) {
        FUN_0603ac70();
    }
    if ((*(u16 *)0x060A13D2 & 0x0010U) != 0) {
        FUN_0603ae7c();
    }

    if ((trig & 0x0001U) != 0) {
        dir = 1;
    }
    if ((trig & 0x0002U) != 0) {
        dir = 2;
    }
    if ((trig & 0x0008U) != 0) {
        dir = 3;
    }
    if ((trig & 0x0004U) != 0) {
        dir = 4;
    }
    if ((trig & 0x1000U) != 0) {
        dir = 5;
    }
    if ((trig & 0x0800U) != 0) {
        dir = 6;
    }

    switch (*(u16 *)0x060A4CF6) {
    case 0:
        FUN_0603b2f6(dir);
        break;
    case 1:
        FUN_0603b89a(dir);
        break;
    case 2:
        FUN_0603b98c(dir);
        break;
    case 3:
        FUN_0603b804(dir);
        break;
    case 4:
        CALL_0603BB1A(dir);
        break;
    case 5:
        CALL_0603BC0A(dir);
        break;
    default:
        break;
    }
}

/* @func 0x0603AC70 DECOMPILED */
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

/* @func 0x0603AE7C DECOMPILED */
void FUN_0603ae7c(void)
{
    s8 idx;
    s32 off;
    u8 *p1;
    s8 *p2;
    s32 i;

    switch (G_060A4CF6) {
    case 0:
        idx = G_060A4CF9;
        off = (s8)((idx * 4 + idx) * 2);
        if (*((s8 *)0x060BFC52 + off) != 0) {
            FUN_0602c84c(0, 26, 0);
        } else {
            FUN_06041974(6);
            G_060A4CF4 = 2;
        }
        break;
    case 1:
        G_060A4CF4 = 15;
        break;
    case 2:
        *(u8 *)0x060A4D1D = 0;
        p1 = (u8 *)0x060A4A5F;
        p2 = (s8 *)0x060A49FC;
        while (p1 < (u8 *)0x060A4A5F + 198) {
            p1[1] = 0;
            p1[0] = 0;
            p1 += 2;
            *p2++ = -1;
            p1[1] = 0;
            p1[0] = 0;
            p1 += 2;
            *p2++ = -1;
            p1[1] = 0;
            p1[0] = 0;
            p1 += 2;
            *p2++ = -1;
        }
        G_060A4CF4 = 18;
        for (i = 0; i < 6; i += 2) {
            FUN_06041974(i);
            FUN_06041974(i + 1);
        }
        break;
    case 3:
        G_060A4CF4 = 21;
        break;
    case 4:
        G_060A4CF4 = 24;
        break;
    case 5:
        G_060A4CF4 = 27;
        break;
    default:
        break;
    }

    G_060A4D08 = 1;
}

/* @func 0x0603AFB4 DECOMPILED */
void FUN_0603afb4(s32 arg0)
{
    u8 buf[384];
    const u8 *src;
    s32 i;
    s16 idx;

    src = (const u8 *)0x060A90E0;
    for (i = 0; i < 384; i++) {
        buf[i] = src[i];
    }

    if (arg0 == 0) {
        idx = *(volatile s16 *)0x060A4CF8;
        FUN_06007ac8(832, 16, buf + ((s32)idx << 6));
        idx = *(volatile s16 *)0x060A4CF8;
        FUN_06007ac8(848, 16, buf + ((s32)idx << 6) + 32);
        idx = *(volatile s16 *)0x060A4CF8;
        FUN_06007ac8(976, 16, buf + ((s32)idx << 5) + 192);
        FUN_06007ac8(928, 16, buf + 288);
        FUN_06007ac8(944, 16, buf + 320);
        FUN_06007ac8(992, 16, buf + 352);
    } else {
        FUN_06007ac8(832, 16, buf + ((arg0 - 1) << 6));
    }
}
