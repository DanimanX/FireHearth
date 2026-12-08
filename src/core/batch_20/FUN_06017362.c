/* ROM 0x06017362 */
// @func 0x06017362 DECOMPILED
#include "sh2.h"

extern void FUN_06016770(u8 *p);
extern u32 FUN_0602c84c(u32 a0, u32 a1, u32 a2);

#define G_0609AB98 (*(volatile u8 *)0x0609AB98)
#define G_0609AB14 (*(volatile u32 *)0x0609AB14)
#define G_0609AC3C (*(volatile u8 *)0x0609AC3C)

/* Guards a per-object wake-up: it bails out while the byte at 0x0609AB98 is
 * set, while the record's word at +0xF0 is non-zero, while the word at +36
 * is non-zero, or while the record's byte at +12 holds one of the five
 * "already running" states 10..14 (`cmp/eq` against 10, 11, 12, 13 and 14).
 *
 * It then takes two bits out of the word at 0x0609AB14 + 28:
 *   r0 = *(u32 *)(0x0609AB14 + 28);
 *   r0 = (r0 >> 16) >> 2 >> 2             (three logical shifts, i.e. >> 20)
 *   r4 = 3 & r0;                         (`mov #3,r4`, `and r0,r4`)
 *   r5 = (s8)r4;
 * and proceeds only for r5 == 1 or r5 == 2 (0 and 3 return).
 *
 * The wake-up itself is:
 *   FUN_06016770(p);
 *   FUN_0602c84c(3, (s8)p[0xFB] * 2 + 20, 5);
 *   p[16] = 1;  p[17] = 1;  *(u8 *)0x0609AC3C = 1;
 * with the FUN_0602c84c arguments in r4/r5/r6 = 3 / level / 5 and the level
 * taken from `mov.b @(r0,r14),r5` (r0 = 0x00FB, sign-extended byte), `shll`
 * and `add #20,r5`. The three byte stores at the end reuse r4 = 1. */
void FUN_06017362(u8 *p)
{
    u32 bits;

    if (G_0609AB98 != 0)
        return;
    if (*(volatile u32 *)(p + 0xF0) != 0)
        return;
    if (*(volatile u32 *)(p + 36) != 0)
        return;
    if (*(volatile u8 *)(p + 12) == 14)
        return;
    if (*(volatile u8 *)(p + 12) == 10)
        return;
    if (*(volatile u8 *)(p + 12) == 11)
        return;
    if (*(volatile u8 *)(p + 12) == 12)
        return;
    if (*(volatile u8 *)(p + 12) == 13)
        return;

    bits = (G_0609AB14 >> 16) >> 2;
    bits = bits >> 2;
    bits = bits & 3;

    if ((s32)(s8)bits != 1 && (s32)(s8)bits != 2)
        return;

    FUN_06016770(p);
    FUN_0602c84c(3, (u32)((s32)(s8)*(volatile u8 *)(p + 0xFB) * 2 + 20), 5);

    *(volatile u8 *)(p + 16) = 1;
    *(volatile u8 *)(p + 17) = 1;
    G_0609AC3C = 1;
}
