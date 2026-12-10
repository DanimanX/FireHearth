/* ROM 0x06038910 */
// @func 0x06038910 DECOMPILED
#include "sh2.h"

extern void FUN_060294aa(void);
extern u32 FUN_060b1ba8(u32 a, u32 b);
extern void FUN_060ac318(s32 arg0);
extern void FUN_060ac348(u32 x, u32 y, s32 arg2);
extern void FUN_060abf2c(u32 tbl);
extern void FUN_060ac32c(void);

/* Updates the 224-line VDP2 line-scroll wave table at 0x060A1950 using the
 * sine table at 0x06056AF0 and phase counter *(u16 *)0x060A47A0, then
 * commits the scroll parameters via FUN_060ac318 / FUN_060ac348 /
 * FUN_060abf2c / FUN_060ac32c. */
void FUN_06038910(void)
{
    const s32 *sin_tbl;
    u32 line;
    s16 i;
    s16 base_y;
    u16 phase;
    u16 ang;

    FUN_060294aa();

    *(u32 *)0x060A14AC = *(u32 *)0x060A14B4;
    *(u32 *)0x060A14B0 = *(u32 *)0x060A14B8;
    *(u32 *)0x060A14BC = *(u32 *)0x060A14B4;
    *(u32 *)0x060A14C0 = *(u32 *)0x060A14B8;

    *(u8 *)0x060A1954 = 0;
    *(u8 *)0x060A1950 = 1;
    *(u8 *)0x060A1951 = 0;
    *(u8 *)0x060A1952 = 1;

    sin_tbl = (const s32 *)0x06056AF0;
    line = 0x060A1950 + 16;

    for (i = 0; i < 224; i++) {
        base_y = (s16)((*(u32 *)0x060A14B0) >> 16);
        phase = *(u16 *)0x060A47A0;
        ang = (u16)(((((u32)(u16)(base_y + i)) << 4) + (((u32)phase) << 2)) * 182);
        *(s32 *)(line + 0) = sin_tbl[ang >> 6] << 1;
        *(u32 *)(line + 8) = FUN_060b1ba8(0x00010000, *(u32 *)0x060A4934);
        line += 12;
    }

    FUN_060ac318(4);
    FUN_060ac348(*(u32 *)0x060A14AC, *(u32 *)0x060A14B0, 0);
    FUN_060abf2c(0x060A1950);
    FUN_060ac32c();
    *(u16 *)0x060A47A0 += 1;
}
