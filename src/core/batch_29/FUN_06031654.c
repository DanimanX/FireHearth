/* ROM 0x06031654 */
// @func 0x06031654 DECOMPILED
#include "sh2.h"

/* Registers one more 0x00020122 entry in the object table and formats the
 * 16-bit argument as three ASCII digits at 0x060A49F0+8..10.
 *
 * Evidence:
 *   The argument is stored as a halfword (`mov.w r4,@r15`) and reloaded with
 *   `mov.w @r15,r13` + `extu.w r13,r13`, so only its low half is used.
 *   Inline pool word 0x060316C8 = 0x0122 is written to pool 0x060316CC =
 *   0x06074430; pool 0x060316D0 = 0x0607AF8C is the entry counter (read,
 *   incremented, stored, and the *old* value zero-extended with `extu.b`),
 *   pool 0x060316D4 = 0x060A6CE8 is the table base indexed by that count*4,
 *   and pool 0x060316D8 = 0x00020122 is the word stored there.
 *   pool 0x060316DC = 0x060A49F0 is the returned record (r0 = r14 at the end)
 *   and pool 0x060316E0 = 0x060A8AB8 is r5 for the pool 0x060316E4 =
 *   0x06056368 -> FUN_06056368(0x060A49F0, 0x060A8AB8) call.
 *   The digits use the two divi helpers, which take their arguments in r0
 *   (divisor) and r1 (dividend): pool 0x060316E8 = 0x06055958 returns the
 *   quotient and pool 0x060316EC = 0x06055AB4 the remainder.  The hundreds
 *   digit (only when the value exceeds 99, `cmp/gt` against 99) is
 *   (value / 100) + '0'; the tens digit is ((value % 100) / 10) + '0'; the
 *   units digit is (value % 10) + '0'.  Plain C puts arguments in r4-r7, so
 *   the r0/r1 setup cannot be reproduced; the C-level order (divisor,
 *   dividend) is the one the helpers read. */
extern void FUN_06056368(u32 a, u32 b);
extern s32 FUN_06055958(s32 divisor, s32 dividend);   /* quotient */
extern s32 FUN_06055ab4(s32 divisor, s32 dividend);   /* remainder */

u8 *FUN_06031654(u32 value)
{
    u8 *rec = (u8 *)0x060A49F0;
    s32 v = (s32)(u16)value;
    u8 n;

    *(vu16 *)0x06074430 = 0x0122;

    n = *(u8 *)0x0607AF8C;
    *(vu8 *)0x0607AF8C = (u8)(n + 1);
    *(vu32 *)(0x060A6CE8 + (u32)(u8)n * 4) = 0x00020122u;

    FUN_06056368(0x060A49F0u, 0x060A8AB8u);

    if (v > 99)
        rec[8] = (u8)(FUN_06055958(100, v) + 48);
    rec[9] = (u8)(FUN_06055958(10, FUN_06055ab4(100, v)) + 48);
    rec[10] = (u8)(FUN_06055ab4(10, v) + 48);

    return rec;
}
