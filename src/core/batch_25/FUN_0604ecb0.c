/* ROM 0x0604ECB0 */
// @func 0x0604ECB0 DECOMPILED
#include "sh2.h"

/* FUN_06055958() is the (value, value << 8) ratio helper that returns the
 * 16-bit angle. */
extern u32 FUN_06055958(u32 a, u32 b);

/* Byte-angle table in High Work RAM (pool literal 0x060A9888), indexed with
 * the zero-extended helper result (`mov.b @(r0,r4)`). */
#define TAB_060A9888 ((const u8 *)0x060A9888)

/* Converts the signed 16-bit pair (a, b) into a 16-bit angle in [0, 0x100).
 * Both arguments are sign-extended with `exts.w`; a zero pair returns 64.
 * The larger magnitude goes in r4 and the smaller is shifted left by 8 into
 * r5, the helper's result indexes the byte table (the r4 >= r5 branch uses
 * TAB[result], the other 64 - TAB[result]).  Negative inputs flip the angle
 * afterwards: 0x80 - angle for a < 0 (`mov.w` word 0x0080 at 0x0604EDBA) and
 * 0x100 - angle for b < 0 (word 0x0100 at 0x0604EDBC).  The magnitudes are
 * formed from the full words (`neg`) and then truncated with `extu.w`. */
u32 FUN_0604ecb0(u32 a, u32 b)
{
    s32 sa = (s16)a;
    s32 sb = (s16)b;
    u32 na = a;
    u32 nb = b;
    u32 x;
    u32 y;
    u32 r;

    if (sa == 0 && sb == 0)
        return 64;
    if (sa < 0)
        na = 0 - na;
    if (sb < 0)
        nb = 0 - nb;
    x = (u16)na;
    y = (u16)nb;
    if (x >= y) {
        u32 t = FUN_06055958(x, y << 8);

        r = TAB_060A9888[(u16)t];
    } else {
        u32 t = FUN_06055958(x << 8, y);

        r = 64 - TAB_060A9888[(u16)t];
    }
    if (sa < 0)
        r = 0x80 - r;
    if (sb < 0)
        r = 0x100 - r;
    return r;
}
