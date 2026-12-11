/* Translation unit tu_06039f52 (0x06039F52..0x0603A2D4, 898 bytes) */
#include "sh2.h"

#define G_060A13D2 (*(u16 *)0x060A13D2)
#define G_060A141A (*(u16 *)0x060A141A)
#define G_060A141C (*(u32 *)0x060A141C)
#define G_060A1458 ((u8 *)0x060A1458)
#define G_060A48F0 (*(u16 *)0x060A48F0)
#define G_060A48F2 (*(u8 *)0x060A48F2)
#define G_060A48F3 (*(u8 *)0x060A48F3)
#define G_060A48F8 (*(s8 *)0x060A48F8)
#define G_060A4928 (*(u32 *)0x060A4928)
#define G_060A4CEC (*(u16 *)0x060A4CEC)
#define G_060A4CF0 (*(u32 *)0x060A4CF0)
#define G_060A4CF4 (*(u16 *)0x060A4CF4)
#define G_060A4CF6 (*(u16 *)0x060A4CF6)
#define G_060A4CF9 (*(s8 *)0x060A4CF9)
#define G_060A4D0A (*(s8 *)0x060A4D0A)
#define G_060A4D0B (*(u8 *)0x060A4D0B)
#define G_060A4D0C (*(u8 *)0x060A4D0C)
#define G_060A4D1C (*(s8 *)0x060A4D1C)
#define G_060A4D24 (*(u32 *)0x060A4D24)
#define G_060A4D28 (*(s8 *)0x060A4D28)
#define G_060A4D66 ((void *)0x060A4D66)
#define G_060BFBB4 (*(u32 *)0x060BFBB4)
#define G_060BFBCC (*(u16 *)0x060BFBCC)
#define G_060BFC30 (*(s8 *)0x060BFC30)
#define G_060BFC31 (*(u8 *)0x060BFC31)
#define G_060BFC32 (*(u8 *)0x060BFC32)
#define G_060BFC33 (*(u8 *)0x060BFC33)
#define G_060BFC49 (*(u8 *)0x060BFC49)

/* @func 0x06039F52 DECOMPILED */
void FUN_06039f52(void)
{
    G_060A4CEC = 0;
    G_060A4CF4 = 0;
    G_060A4CF6 = 0;
    G_060A48F3 = 0;
    G_060A48F2 = 0;
    ((void (*)(void))0x060397BC)();
    ((void (*)(void))0x0603DF90)();
    if (G_060BFBB4 == 0 && G_060A141A != 2) {
        G_060BFC49 = 5;
    }
    if (G_060BFBB4 != 0) {
        G_060A4D0B = G_060BFC31;
        ((void (*)(u32))0x0603C64C)(0x060BFBB4u);
        G_060A4D0C = G_060BFC32;
        ((void (*)(u32))0x0603C686)(0x060BFBB4u);
        ((void (*)(u32))0x0603C72C)(G_060BFC33);
    }
}

/* @func 0x06039FBA DECOMPILED */
void FUN_06039fba(void)
{
    u32 i;

    switch (G_060A4CEC) {
    case 0:
        if (((u32 (*)(void))0x060416BE)() != 0) {
            break;
        }
        if (((u32 (*)(void))0x06018E5A)() == 0) {
            break;
        }
        if (((u32 (*)(u16))0x0601DBAE)(982) == 1) {
            break;
        }
        if (((u32 (*)(void))0x0600613C)() != 1) {
            break;
        }
        if (((u32 (*)(void))0x06006144)() != 1) {
            break;
        }
        if (G_060A48F3 == 2) {
            break;
        }
        if ((G_060A13D2 & 0x0080) != 0) {
            break;
        }
        if (G_060BFBCC == 0) {
            break;
        }
        if (G_060A4928 != 0) {
            break;
        }
        ((void (*)(void))0x06030E6E)();
        G_060A4CEC = 1;
        G_060A48F0 = 1;
        break;

    case 1:
        if (((u32 (*)(void))0x06030E7E)() == 0) {
            break;
        }
        G_060A4CEC = 2;
        ((void (*)(void))0x0603A4E8)();
        return;

    case 2:
        ((void (*)(void))0x0603A2D4)();
        ((void (*)(void))0x0603992C)();
        ((void (*)(void))0x060399B8)();
        ((void (*)(void))0x06039A44)();
        ((void (*)(void))0x0603A54C)();
        ((void (*)(u32, u32, u32, u32, u32, u32))0x060418AC)(
            6, 24, 160, 304, 208, G_060A4CF0);
        ((void (*)(u32, u32))0x060419B8)(6, 0);
        for (i = 0; i < 6; i++) {
            u16 y = (u16)(i * 16);
            ((void (*)(u32, u32, u32, u32, u32, u32))0x060418AC)(
                i, 40, (u32)(y + 28), 288, (u32)(y + 60), G_060A4CF0);
            ((void (*)(u32, u32))0x060419B8)(i, 0);
        }
        G_060A4CEC = 3;
        break;

    case 3:
        ((void (*)(void))0x0603A574)();
        G_060A4D0A++;
        break;

    case 4:
        ((void (*)(void))0x060419EC)();
        ((void (*)(void))0x06039EA4)();
        ((void (*)(void))0x06030E88)();
        ((void (*)(u32, u32, void *))0x06007AC8)(0, 1024, G_060A4D66);
        ((void (*)(s8))0x06030A0C)(G_060BFC30);
        ((void (*)(s8))0x0601D198)(G_060BFC30);
        G_060A4CEC = 5;
        break;

    case 5:
        if (((u32 (*)(void))0x06030E98)() == 0) {
            break;
        }
        G_060BFC30 = G_060A4CF9;
        G_060A48F0 = 0;
        G_060A4CEC = 0;
        if (G_060A4D24 == 1) {
            G_060A48F3 = 1;
            G_060A4D24 = 0;
        }
        if (G_060A4D1C != 0) {
            G_060A48F8 = G_060A4D1C;
            G_060A4D1C = 0;
        }
        if (G_060A4D28 == 1) {
            *(u16 *)(G_060A1458 + 32) = 0;
            *(u16 *)(G_060A1458 + 34) = 0;
            G_060A4D28 = 0;
            ((void (*)(u32, u32, u32))0x0602C84C)(3, 28, 7);
            G_060A141C = 4;
        }
        break;
    }
}
