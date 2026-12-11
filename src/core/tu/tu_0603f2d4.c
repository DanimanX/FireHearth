/* Translation unit tu_0603f2d4 (0x0603F2D4..0x0603F518, 580 bytes) */
#include "sh2.h"

extern void FUN_060acb08(u32, u32, u32, u32, u32);
extern void FUN_06055f78(u32, u32, u32);
extern void FUN_0602d42c(void);
extern void FUN_0603f0ba(void);
extern void FUN_0603f182(s32 a);
extern void FUN_0603f0e2(s16 main_idx, s16 sub_idx);
extern void FUN_0603f092(void);
extern void FUN_0602d184(u16 track, u8 arg1, u8 arg2);
extern void FUN_0602d316(void);

#define G_060A13D2 (*(volatile u16 *)0x060A13D2)
#define G_060A4D14 (*(volatile s16 *)0x060A4D14)
#define G_060A4D16 (*(volatile s16 *)0x060A4D16)
#define G_060A4D18 (*(volatile s16 *)0x060A4D18)
#define G_060A4D1A (*(volatile s16 *)0x060A4D1A)

/* @func 0x0603F2D4 DECOMPILED */
void FUN_0603f2d4(void)
{
    u32 o = *(u32 *)0x06074888;
    u32 base = o + 16;
    u32 end = base + 2 * (u32)*(u16 *)(o + 2);

    FUN_060acb08(8, 0, 0x100, base, end);
    FUN_06055f78(0x25C00200, end, *(u32 *)(o + 12));
    FUN_06055f78(0x25C00000, 0x0607489C, 0xA0);
}

/* @func 0x0603F310 DECOMPILED */
void FUN_0603f310(void)
{
    u16 btns;
    s16 cur;
    s32 rem;
    s32 scrolled;
    s32 track;

    btns = G_060A13D2;
    cur = G_060A4D16;

    if ((btns & 0x1000) != 0 && cur != 0) {
        FUN_0602d42c();
        G_060A4D14 = (s16)(G_060A4D14 - 1);
        if (G_060A4D14 < 0) {
            G_060A4D14 = 2;
        }
        FUN_0603f0ba();
        FUN_0603f0e2(G_060A4D16, G_060A4D14);
        FUN_0603f2d4();
        FUN_0603f092();
        return;
    }

    if ((btns & 0x0800) != 0 && cur != 0) {
        FUN_0602d42c();
        G_060A4D14 = (s16)(G_060A4D14 + 1);
        if (G_060A4D14 > 2) {
            G_060A4D14 = 0;
        }
        FUN_0603f0ba();
        FUN_0603f0e2(G_060A4D16, G_060A4D14);
        FUN_0603f2d4();
        FUN_0603f092();
        return;
    }

    rem = cur % 2;

    if ((btns & 0x0008) != 0) {
        if ((G_060A4D14 == 0 && cur > 0) || (G_060A4D14 != 0 && cur > 1)) {
            FUN_0602d42c();
            G_060A4D16 = (s16)(G_060A4D16 - 1);
            scrolled = 0;
            if (rem == 0) {
                G_060A4D18 = (s16)(G_060A4D18 - 1);
                if (G_060A4D18 >= 0) {
                    scrolled = 1;
                } else {
                    G_060A4D18 = 0;
                }
            }
            FUN_0603f0ba();
            if (scrolled > 0) {
                FUN_0603f182(0);
            }
            FUN_0603f0e2(G_060A4D16, G_060A4D14);
            FUN_0603f2d4();
            FUN_0603f092();
            return;
        }
    }

    if ((btns & 0x0004) != 0 && cur < G_060A4D1A) {
        FUN_0602d42c();
        G_060A4D16 = (s16)(G_060A4D16 + 1);
        scrolled = 0;
        if (rem == 1) {
            G_060A4D18 = (s16)(G_060A4D18 + 1);
            if (G_060A4D18 <= 29) {
                scrolled = 1;
            } else {
                G_060A4D18 = 29;
            }
        }
        FUN_0603f0ba();
        if (scrolled > 0) {
            FUN_0603f182(0);
        }
        FUN_0603f0e2(G_060A4D16, G_060A4D14);
        FUN_0603f2d4();
        FUN_0603f092();
        return;
    }

    if ((btns & 0x0060) != 0) {
        FUN_0602d42c();
        track = ((s32)G_060A4D16 >> 1) * 10 + (G_060A4D16 & 1) * 3 + G_060A4D14 + 1999;
        FUN_0602d184((u16)track, 0x80, 0);
    }

    FUN_0602d316();
}
