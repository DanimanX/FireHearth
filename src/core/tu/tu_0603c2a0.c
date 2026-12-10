/* Translation unit tu_0603c2a0 (0x0603C2A0..0x0603C3CC, 300 bytes) */
#include "sh2.h"

#define G_060A4CF4 (*(s16 *)0x060A4CF4)
#define G_060A4D2A (*(s16 *)0x060A4D2A)
#define G_060A4D2C (*(s16 *)0x060A4D2C)
#define G_060A4D2E (*(s16 *)0x060A4D2E)
#define G_060A4D30 (*(s16 *)0x060A4D30)
#define G_060A4D34 (*(s16 *)0x060A4D34)
#define G_060A4D38 (*(s16 *)0x060A4D38)
#define G_060A4D3A (*(s16 *)0x060A4D3A)
#define G_060A4D3E (*(s16 *)0x060A4D3E)
#define G_060A4D42 (*(s16 *)0x060A4D42)
#define G_060A4D48 (*(s16 *)0x060A4D48)
#define G_060A4D4A (*(s16 *)0x060A4D4A)
#define G_060A4D50 (*(s16 *)0x060A4D50)
#define G_060A4D54 (*(s16 *)0x060A4D54)
#define G_060A4D56 (*(s16 *)0x060A4D56)
#define G_060A4D5A (*(s16 *)0x060A4D5A)
#define G_060A4D60 (*(s16 *)0x060A4D60)
#define G_060A4D64 (*(s16 *)0x060A4D64)

/* ROM 0x0603C2A0 */
// @func 0x0603C2A0 DECOMPILED
void FUN_0603c2a0(void)
{
    if (G_060A4D2A >= 16) {
        G_060A4CF4 = 6;
    } else {
        G_060A4D2A += 16;
        G_060A4D2E -= 16;
        G_060A4D34 += 16;
        G_060A4D38 += 16;
        G_060A4D3A -= 16;
        G_060A4D3E += 16;
        G_060A4D42 -= 16;
        G_060A4D48 -= 16;
    }
}

/* ROM 0x0603C2F4 */
// @func 0x0603C2F4 DECOMPILED
void FUN_0603c2f4(void)
{
    if (G_060A4D48 >= 360) {
        G_060A4CF4 = 3;
    } else {
        G_060A4D2C -= 16;
        G_060A4D30 -= 16;
        G_060A4D34 -= 16;
        G_060A4D38 -= 16;
        G_060A4D3A += 16;
        G_060A4D3E -= 16;
        G_060A4D42 += 16;
        G_060A4D48 += 16;
        G_060A4D4A -= 16;
        G_060A4D50 -= 16;
        G_060A4D54 -= 16;
        G_060A4D56 -= 16;
        G_060A4D5A += 16;
        G_060A4D60 -= 16;
        G_060A4D64 -= 16;
    }
}
