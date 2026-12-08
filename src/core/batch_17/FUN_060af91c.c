/* ROM 0x060AF91C */
// @func 0x060AF91C DECOMPILED
#include "sh2.h"

extern void FUN_06042e00(u32, u32, u32);
extern void FUN_06042e04(void);
extern void FUN_060b0ca6(u32, s32);

/* Table bookkeeping for the 10-byte records based at *(u32 *)0x060C3BE0,
 * addressed by the record word at +0. If the index (zero-extended by
 * `extu.w`) is past the count at 0x060C3BE4, FUN_06042e00 is called with
 * three constant blocks (0x060C58B4, 0x060C57C4, 0x060C577C) and
 * FUN_06042e04 once more; the index is still used afterwards.
 *
 * The record's first word is the live flag: when set, FUN_060b0ca6 gets the
 * word at record+0 and the word at +8 (sign-extended by `mov.w`), and the
 * flag is cleared. Offsets are scaled by 10 (shll2, add, shll). */
void FUN_060af91c(u32 idx)
{
    u32 *base = (u32 *)0x060C3BE0;
    u32 off;
    u8 *rec;

    if (idx >= *(vu32 *)0x060C3BE4) {
        FUN_06042e00(0x060C58B4, 0x060C57C4, 0x060C577C);
        FUN_06042e04();
    }

    off = 10 * idx;
    rec = (u8 *)(*base + off);

    if (*(vu16 *)rec != 0) {
        FUN_060b0ca6((u32)*(volatile u16 *)rec,
                     (s32)*(volatile s16 *)(rec + 8));
        *(vu16 *)(*base + off) = 0;
    }
}
