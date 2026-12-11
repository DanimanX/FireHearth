/* Translation unit tu_0603a574 (0x0603A574..0x0603A9AE) */
#include "sh2.h"

#define G_060A4CF4 (*(u16 *)0x060A4CF4)
#define G_060A4CEC (*(s16 *)0x060A4CEC)
#define G_060A4CF6 (*(s16 *)0x060A4CF6)
#define G_060A4CFA (*(s16 *)0x060A4CFA)
#define G_060A4D0C (*(s8  *)0x060A4D0C)
#define G_060A4D0B (*(s8  *)0x060A4D0B)
#define G_060BFC32 (*(s8  *)0x060BFC32)
#define G_060BFC31 (*(s8  *)0x060BFC31)
#define G_060A4D02 (*(s16 *)0x060A4D02)

#define S16_AT(addr) (*(s16 *)(addr))
#define S8_AT(addr)  (*(s8  *)(addr))
#define U8_AT(addr)  (*(u8  *)(addr))
#define U32_AT(addr) (*(u32 *)(addr))

extern void FUN_06041938(u32 arg0, u32 arg1);
extern void FUN_0602c84c(u32 arg0, u32 arg1, u32 arg2);
extern void FUN_0603afb4(u32 arg0);
extern void FUN_0603e06c(void);
extern void FUN_0603c2a0(void);
extern void FUN_0603c2f4(void);
extern void FUN_06039eec(void);
extern void FUN_060399b8(void);
extern void FUN_06039a44(void);
extern void FUN_06039b08(void);
extern void FUN_06039e04(void);
extern void FUN_06039c08(void);
extern void FUN_0603bd3c(s32 arg0);
extern void FUN_0603c3cc(void);
extern void FUN_0603be50(void);
extern void FUN_0603be9c(void);
extern void FUN_0603bf28(void);
extern void FUN_0603bf92(void);
extern void FUN_0603bfd6(void);
extern void FUN_0603c064(void);
extern void FUN_0603a9ae(void);
extern void FUN_0603c0a8(void);
extern void FUN_0603c0c4(void);
extern void FUN_0603e4b4(void);
extern void FUN_0603c0fc(void);
extern void FUN_0603c116(void);
extern void FUN_0603c48e(void);
extern void FUN_0603c188(void);
extern void FUN_0603c1b4(void);
extern void FUN_0603c450(s32 arg0);
extern void FUN_0603c1e0(void);
extern void FUN_0603c1fc(void);
extern void FUN_0603c22c(void);
extern void FUN_0603c24e(void);
extern void FUN_0603b160(void);
extern void FUN_0603b1c6(void);
extern s16 FUN_06027f50(s16 arg0);
extern u32 FUN_060311a0(s32 arg0);

void FUN_0603a808(void);

/* @func 0x0603A574 DECOMPILED */
void FUN_0603a574(void)
{
    switch (G_060A4CF4) {
    case 0:
        FUN_0603a808();
        FUN_0603afb4(0);
        FUN_0603e06c();
        G_060A4CF4 = 1;
        FUN_0602c84c(0, 0, 0);
        break;
    case 1:
        FUN_0603c2a0();
        break;
    case 2:
        FUN_0603c2f4();
        break;
    case 3:
        G_060A4CF4 = 0;
        G_060A4CF6 = 0;
        G_060A4CEC = 4;
        FUN_0602c84c(0, 1, 0);
        break;
    case 4:
        FUN_06039eec();
        FUN_060399b8();
        FUN_06039a44();
        FUN_0603afb4(0);
        G_060A4CF4 = 7;
        G_060A4CF6 = 0;
        FUN_0602c84c(0, 1, 0);
        break;
    case 5:
        FUN_06039eec();
        FUN_06039b08();
        if (G_060A4CFA == 6) {
            FUN_06039e04();
        } else {
            FUN_06039c08();
        }
        G_060A4D0C = G_060BFC32;
        G_060A4D0B = G_060BFC31;
        FUN_0603bd3c(G_060A4CFA);
        FUN_0602c84c(0, 0, 0);
        break;
    case 6:
        FUN_0603c3cc();
        FUN_0603a9ae();
        break;
    case 7:
        FUN_0603be50();
        break;
    case 8:
        FUN_0603be9c();
        break;
    case 9:
        FUN_0603bf28();
        break;
    case 10:
        FUN_0603bf92();
        break;
    case 11:
        FUN_0603bfd6();
        break;
    case 12:
        FUN_0603c064();
        break;
    case 13:
        FUN_0603a9ae();
        FUN_06041938(6, 28);
        break;
    case 14:
        FUN_0603c0a8();
        break;
    case 15:
        FUN_0603c0c4();
        break;
    case 16:
        FUN_06041938(6, 29);
        FUN_0603e4b4();
        FUN_0603a9ae();
        break;
    case 17:
        FUN_0603c0fc();
        break;
    case 18:
        FUN_0603c116();
        break;
    case 19:
        FUN_0603c48e();
        FUN_0603a9ae();
        break;
    case 20:
        FUN_0603c188();
        break;
    case 21:
        FUN_0603c1b4();
        break;
    case 22:
        FUN_0603c450(G_060A4D02);
        FUN_0603a9ae();
        break;
    case 23:
        FUN_0603c1e0();
        break;
    case 24:
        FUN_0603c1fc();
        break;
    case 25:
        FUN_06041938(6, 26);
        FUN_0603a9ae();
        break;
    case 26:
        FUN_0603c22c();
        break;
    case 27:
        FUN_0603c24e();
        break;
    default:
        break;
    }

    FUN_0603b160();
    FUN_0603b1c6();
}

/* @func 0x0603A808 DECOMPILED */
void FUN_0603a808(void)
{
    S16_AT(0x060A4D2A) = -192;
    S16_AT(0x060A4D2C) = 16;
    S16_AT(0x060A4D2E) = 496;
    S16_AT(0x060A4D30) = 16;
    S16_AT(0x060A4D32) = 152;
    S16_AT(0x060A4D34) = -188;
    S16_AT(0x060A4D36) = 32;
    S16_AT(0x060A4D38) = -128;
    S16_AT(0x060A4D3A) = 392;
    S16_AT(0x060A4D3C) = 48;
    S16_AT(0x060A4D3E) = -192;
    S16_AT(0x060A4D40) = 104;
    S16_AT(0x060A4D42) = 328;
    S16_AT(0x060A4D44) = 96;
    S16_AT(0x060A4D46) = 16;
    S16_AT(0x060A4D48) = 360;
    S16_AT(0x060A4D4A) = -192;
    S16_AT(0x060A4D4C) = 16;
    S16_AT(0x060A4D4E) = 16;
    S16_AT(0x060A4D50) = -192;
    S16_AT(0x060A4D52) = 16;
    S16_AT(0x060A4D54) = -200;
    S16_AT(0x060A4D56) = -192;
    S16_AT(0x060A4D58) = 96;
    S16_AT(0x060A4D5A) = 472;
    S16_AT(0x060A4D5C) = 8;
    S16_AT(0x060A4D5E) = 16;
    S16_AT(0x060A4D60) = -192;
    S16_AT(0x060A4D62) = 16;
    S16_AT(0x060A4D64) = -200;

    if (FUN_06027f50(S16_AT(0x060BFBCC)) == 2) {
        S16_AT(0x060A4CFA) = 6;
    } else {
        S16_AT(0x060A4CFA) = 4;
    }

    S16_AT(0x060A4CFC) = 0;
    S16_AT(0x060A4CFE) = 0;
    S16_AT(0x060A4D00) = 0;
    S16_AT(0x060A4D02) = 5;
    S16_AT(0x060A4D04) = 0;

    S16_AT(0x060A4CF8) = (s16)S8_AT(0x060BFC30);
    S8_AT(0x060A4D0B) = S8_AT(0x060BFC31);
    S8_AT(0x060A4D0C) = S8_AT(0x060BFC32);
    if (U8_AT(0x060BFC33) != 0) {
        U8_AT(0x060A4D0D) = 1;
    } else {
        U8_AT(0x060A4D0D) = 0;
    }

    U32_AT(0x060A4D20) = FUN_060311a0(1);
    U8_AT(0x060A4D1D) = 0;
}
