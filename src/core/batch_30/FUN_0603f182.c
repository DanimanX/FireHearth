/* ROM 0x0603F182 */
// @func 0x0603F182 DECOMPILED
#include "sh2.h"

/* Snapshots a 13-byte template, optionally writes two decimal digits into it
 * and hands the record to FUN_060067F0.
 *   The 13 `mov.b @(n,r3)` / `mov.b r0,@(n,r2)` pairs copy bytes 0..12 from
 *   pool 0x0603F2A0 = 0x060A95BE to the local record at sp.
 *   `mov r4,r0` then `cmp/eq #1,r0`: when arg1 is 1 the digit block is
 *   skipped.
 *     FUN_06055958(10, (s16)*(u16 *)0x060A4D18) + 48 -> byte 6
 *         (pool 0x0603F2A4 = 0x060A4D18; the divider takes the divisor in r0
 *          and the dividend in r1, `mov r4,r0` in the `jsr` delay slot,
 *          r4 = 10 set at 0x0603F1CA)
 *     FUN_06055AB4(10, (s16)*(u16 *)0x060A4D18) + 48 -> byte 7
 *         (pool 0x0603F2A8 / 0x0603F2AC; remainder twin)
 *   Then FUN_060067F0(record, *(u32 *)0x06074884) with pools 0x0603F2B0 and
 *   0x0603F2B4.  void. */
extern s32 FUN_06055958(s32 divisor, s32 dividend);
extern s32 FUN_06055ab4(s32 divisor, s32 dividend);
extern u32 FUN_060067f0(u32 record, u32 a);

void FUN_0603f182(u32 a)
{
    u8 rec[16];
    u32 i;
    s16 v;

    for (i = 0; i < 13; i++)
        rec[i] = *(u8 *)(0x060A95BE + i);

    if (a != 1) {
        v = (s16)*(u16 *)0x060A4D18;
        rec[6] = (u8)(FUN_06055958(10, v) + 48);
        rec[7] = (u8)(FUN_06055ab4(10, v) + 48);
    }

    FUN_060067f0((u32)rec, *(u32 *)0x06074884);
}
