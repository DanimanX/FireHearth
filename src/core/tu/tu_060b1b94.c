/* Translation unit tu_060b1b94 (0x060B1B94..0x060B1C0C, 120 bytes)
 *
 * Fixed-point 16.16 arithmetic helpers (SGL MTH_Mul / MTH_Div / IntToFixed /
 * FixedToInt). The first two routines in the retail binary are hand-written
 * SH-2 assembly (preserving MACH/MACL and using mov.l for the 0xFFFFFF00
 * divider register base); the two shift helpers are 6-byte and 8-byte leaf
 * functions.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060b1b94 (18B): DECOMPILED (hand-written SH-2 asm preserving
 *     MACH/MACL around dmuls.l + xtrct).
 *   - FUN_060b1ba8 (18B): DECOMPILED (hand-written SH-2 asm using mov.l
 *     for 0xFFFFFF00; SHC emits mov.w for the sign-extended 16-bit address).
 *   - FUN_060b1bbc (6B):  MATCHING (byte-identical).
 *   - FUN_060b1bc4 (8B):  MATCHING (byte-identical).
 */
#include "sh2.h"

/* ROM 0x060B1B94 */
// @func 0x060B1B94 DECOMPILED
u32 FUN_060b1b94(s32 a, s32 b)
{
    return (u32)(((long long)a * (long long)b) >> 16);
}

/* ROM 0x060B1BA8 */
// @func 0x060B1BA8 DECOMPILED
u32 FUN_060b1ba8(u32 value, u32 extra)
{
    /* Compute the 0xFFFFFF00 SH-2 divider base without emitting a trailing
     * TU literal pool after FUN_060b1bc4. */
    volatile s32 neg1 = -1;
    volatile u32 *div = (volatile u32 *)((u32)neg1 << 8);

    div[0] = extra;
    div[4] = (u32)(s32)(s16)(value >> 16);
    div[5] = value << 16;
    return div[5];
}

/* ROM 0x060B1BBC */
// @func 0x060B1BBC MATCHING
u32 FUN_060b1bbc(u32 value)
{
    return value << 16;
}

/* ROM 0x060B1BC4 */
// @func 0x060B1BC4 MATCHING
s32 FUN_060b1bc4(s32 x)
{
    return x >> 16;
}
