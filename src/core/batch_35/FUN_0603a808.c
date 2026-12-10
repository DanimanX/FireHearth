/* ROM 0x0603A808 */
// @func 0x0603A808 DECOMPILED
#include "sh2.h"

extern s16 FUN_06027f50(s16 arg0);
extern u32 FUN_060311a0(s32 arg0);

#define S16_AT(addr) (*(volatile s16 *)(addr))
#define S8_AT(addr)  (*(volatile s8  *)(addr))
#define U8_AT(addr)  (*(volatile u8  *)(addr))
#define U32_AT(addr) (*(volatile u32 *)(addr))

/* Initializes the option/menu layout coordinates at 0x060A4D2A..0x060A4D64,
 * sets menu item count (6 or 4) based on FUN_06027f50(0x060BFBCC), copies
 * configuration flags from 0x060BFC30..0x060BFC33, and allocates state via
 * FUN_060311a0(1). */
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
    U8_AT(0x060A4D0D) = (U8_AT(0x060BFC33) != 0) ? 1u : 0u;

    U32_AT(0x060A4D20) = FUN_060311a0(1);
    U8_AT(0x060A4D1D) = 0;
}
