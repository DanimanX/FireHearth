/* ROM 0x060088EA */
// @func 0x060088EA DECOMPILED
#include "sh2.h"

/* Formats the signed 16-bit argument as four ASCII digits into bytes 3..6 of
 * the work-RAM record at 0x06057CC0, then returns that record pointer.
 *
 * Evidence:
 *   `exts.w r4,r6` at entry - only the low half of arg1 is used.
 *   pool 0x0600898C = 0x06057CC0 (HIGH_WORK_RAM) is r5, the returned pointer
 *   (`mov r5,r0` in the rts delay slot).
 *   The four stores are `mov.b r0,@(3,r5)` .. `@(6,r5)` after `add #48,r0`,
 *   i.e. digit + '0'.
 *   The two helpers take their arguments in r0 (divisor) and r1 (dividend),
 *   not r4/r5: pool 0x06008990 = 0x06055958 is the signed divide helper
 *   (`tst r0,r0` divide-by-zero trap, `div1` loop, quotient in r0) and pool
 *   0x06008994 = 0x06055AB4 is its remainder twin.
 *   The literal for the first call is `mov.w 0x6008960,r0`, pool word
 *   0x06008960 = 0x03E8 = 1000.
 *   Call sequence: value/1000, (value/100)%10, (value%100)/10, value%10.
 *
 * Plain C places arguments in r4-r7, so the r0/r1 setup of these two helper
 * calls cannot be reproduced; the C-level argument order (divisor, dividend)
 * is the one the helpers read. */
extern s32 FUN_06055958(s32 divisor, s32 dividend); /* quotient */
extern s32 FUN_06055ab4(s32 divisor, s32 dividend); /* remainder */

#define G_06057CC0 0x06057CC0u

u8 *FUN_060088ea(u32 value)
{
    s16 v = (s16)value;
    u8 *p = (u8 *)G_06057CC0;

    p[3] = (u8)(FUN_06055958(1000, v) + 48);
    p[4] = (u8)(FUN_06055ab4(10, FUN_06055958(100, v)) + 48);
    p[5] = (u8)(FUN_06055958(10, FUN_06055ab4(100, v)) + 48);
    p[6] = (u8)(FUN_06055ab4(10, v) + 48);
    return p;
}
