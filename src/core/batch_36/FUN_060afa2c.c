/* ROM 0x060AFA2C */
// @func 0x060AFA2C DECOMPILED
#include "sh2.h"

/* Looks up a 16-bit value at stride 10 from the table pointer at 0x060C3BE0,
 * after bounds-checking the 16-bit index against the limit at 0x060C3BE4.
 * On out-of-range index, reports via FUN_06042e00 + FUN_06042e04 and still
 * performs the lookup. */
extern void FUN_06042e00(u32 a, u32 b, u32 c);
extern void FUN_06042e04(void);

#define G_060C3BE0 (*(volatile u32 *)0x060C3BE0)
#define G_060C3BE4 (*(volatile s32 *)0x060C3BE4)

s16 FUN_060afa2c(u16 idx)
{
    u8 *table;

    if ((s32)(u32)idx >= G_060C3BE4) {
        FUN_06042e00(0x060C58B4, 0x060C57FC, 0x060C577C);
        FUN_06042e04();
    }

    table = (u8 *)G_060C3BE0;
    return *(s16 *)(table + (u32)idx * 10);
}
