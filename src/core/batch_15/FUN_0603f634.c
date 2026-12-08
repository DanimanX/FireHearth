/* ROM 0x0603F634 */
// @func 0x0603F634 DECOMPILED
#include "sh2.h"

/* Latches the byte at +2 of the record in r4 to the state of bit mask 0x70 in
 * one of two hardware cells, but only while the signed byte at +1 is positive.
 *   v = (s8)p[1];
 *   if (v <= 0) return v;                     (`mov.b @(1,r4)` / `cmp/pl` / bf)
 *   if (p[2] == 0) {                          (`mov.b @(2,r4)` / `tst`, bt/s)
 *       if ((*(u16 *)0x060A13D2) & 0x70) { p[2] = 1; return 1; }
 *       return 0;
 *   }
 *   if ((*(u16 *)0x060A13D0) & 0x70) return (s8)p[2];
 *   p[2] = 0;
 *   return 0;
 * Mask 0x70 = `mov #112,r5`; `extu.w` zero-extends the halfword before `tst`.
 * The two cells sit 2 bytes apart (0x060A13D0 / 0x060A13D2); which pad or
 * timer they belong to is not confirmed. The bytes at +1/+2 are the record's
 * own flags; their meaning is unknown. */
#define G_060A13D0 (*(volatile u16 *)0x060A13D0)
#define G_060A13D2 (*(volatile u16 *)0x060A13D2)

s32 FUN_0603f634(u8 *p)
{
    s32 v = (s8)p[1];

    if (v <= 0)
        return v;
    if (p[2] == 0) {
        if ((G_060A13D2 & 0x70) != 0) {
            p[2] = 1;
            return 1;
        }
        return 0;
    }
    if ((G_060A13D0 & 0x70) != 0)
        return (s8)p[2];
    p[2] = 0;
    return 0;
}
