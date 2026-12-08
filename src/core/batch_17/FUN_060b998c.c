/* ROM 0x060B998C */
// @func 0x060B998C DECOMPILED
#include "sh2.h"

/* Reads the two bytes at 0x0000FE12 / 0x0000FE13 (the `mov.w` pool words at
 * 0x060B99C6 / 0x060B99C8 are those *addresses*: 0xFE12 and 0xFE13) and
 * combines them big-endian into a 16-bit tick counter.
 *
 * When the new value is lower than the last one stored at 0x060C47E8 the
 * 32-bit accumulator at 0x060C47E4 is advanced by 0x100 (`mov.w` pool at
 * 0x060B99CA), the counter is latched, and the high byte of the tick plus the
 * accumulator is returned. */
u32 FUN_060b998c(void)
{
    u16 v;
    u32 hi;

    v = (u16)((*(volatile u8 *)0x0000FE12 << 8) | *(volatile u8 *)0x0000FE13);

    if (v < *(vu16 *)0x060C47E8)
        *(vu32 *)0x060C47E4 += 0x100;

    *(vu16 *)0x060C47E8 = v;

    hi = v;
    hi >>= 8;
    hi &= 255;
    return hi + *(vu32 *)0x060C47E4;
}
