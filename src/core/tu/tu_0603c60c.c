/* Translation unit tu_0603c60c (0x0603C60C..0x0603C72C, 288 bytes)
 *
 * Options menu sound cue and controller/button config mapping helpers.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0603c60c (22B): DECOMPILED (CLOSE 100% of 10 insns; pool offset +8B
 *                         due to FUN_0603c686 size difference)
 *   - FUN_0603c622 (42B): DECOMPILED (CLOSE 100% of 20 insns; pool offset +8B
 *                         due to FUN_0603c686 size difference)
 *   - FUN_0603c64c (58B): DECOMPILED (73% of 28 insns; exact size, SHC hoists
 *                         small immediates instead of fixed-address pointers)
 *   - FUN_0603c686 (94B): DECOMPILED (82% of 47 insns; SHC folds adjacent
 *                         fixed-address pointers via add #-2 and saves r11)
 */
#include "sh2.h"

#define CALL_0602C84C ((void (*)(s32, s32, s32))0x0602C84C)

#define G_060A4D02 (*(s16 *)0x060A4D02)
#define G_060A4D0B (*(s8  *)0x060A4D0B)
#define G_060A4D0C (*(s8  *)0x060A4D0C)

#define G_060BFBBC (*(u16 *)0x060BFBBC)
#define G_060BFBBE (*(u16 *)0x060BFBBE)
#define G_060BFBC0 (*(u16 *)0x060BFBC0)
#define G_060BFBC2 (*(u16 *)0x060BFBC2)
#define G_060BFBC4 (*(u16 *)0x060BFBC4)
#define G_060BFBC6 (*(u16 *)0x060BFBC6)
#define G_060BFBC8 (*(u16 *)0x060BFBC8)
#define G_060BFBCA (*(u16 *)0x060BFBCA)
#define G_060BFC31 (*(s8  *)0x060BFC31)
#define G_060BFC32 (*(s8  *)0x060BFC32)
#define G_060BFC49 (*(u8  *)0x060BFC49)

/* ROM 0x0603C60C */
// @func 0x0603C60C DECOMPILED
void FUN_0603c60c(s16 a0, s16 a1)
{
    if (a0 != a1) {
        CALL_0602C84C(0, 15, 0);
    }
}

/* ROM 0x0603C622 */
// @func 0x0603C622 DECOMPILED
void FUN_0603c622(void)
{
    switch (G_060A4D02) {
    case 0:
        G_060BFC49 = 0;
        break;
    case 1:
        G_060BFC49 = 5;
        break;
    case 2:
        G_060BFC49 = 10;
        break;
    }
}

/* ROM 0x0603C64C */
// @func 0x0603C64C DECOMPILED
void FUN_0603c64c(void)
{
    G_060BFC31 = G_060A4D0B;
    switch (G_060BFC31) {
    case 0:
        G_060BFBBC = 64;
        G_060BFBBE = 32;
        G_060BFBC0 = 16;
        break;
    case 1:
        G_060BFBBC = 16;
        G_060BFBBE = 64;
        G_060BFBC0 = 32;
        break;
    }
}

/* ROM 0x0603C686 */
// @func 0x0603C686 DECOMPILED
void FUN_0603c686(void)
{
    G_060BFC32 = G_060A4D0C;
    switch (G_060BFC32) {
    case 0:
        G_060BFBC2 = 0x0400;
        G_060BFBC4 = 0x0200;
        G_060BFBC6 = 0x0100;
        G_060BFBC8 = 0x1000;
        G_060BFBCA = 0x0800;
        break;
    case 1:
        G_060BFBC2 = 0x0400;
        G_060BFBC4 = 0x1000;
        G_060BFBC6 = 0x0800;
        G_060BFBC8 = 0x0200;
        G_060BFBCA = 0x0100;
        break;
    case 2:
        G_060BFBC2 = 0x0100;
        G_060BFBC4 = 0x1000;
        G_060BFBC6 = 0x0800;
        G_060BFBC8 = 0x0400;
        G_060BFBCA = 0x0200;
        break;
    }
}
