/* ROM 0x0603C0C4 */
// @func 0x0603C0C4 DECOMPILED
#include "sh2.h"

/* Ticks the countdown halfword at 0x060A4D4A and, once it has run out,
 * switches the mode word over to state 4 - or to state 17 plus a two-word
 * status update when the "armed" halfword is clear.
 *
 * Evidence:
 *   pool 0x0603C170 = 0x060A4D4A (HIGH_WORK_RAM) is the countdown; the
 *   comparison uses inline pool word 0x0603C152 = 0xFF40, sign-extended to
 *   -192 by `mov.w` and tested with signed `cmp/gt`.
 *   The countdown path subtracts 16 (`add #-16,r0`) and stores the halfword
 *   back at 0x0603C0F2/0x0603C0F6.
 *   pool 0x0603C174 = 0x060A4D08 is tested with `tst r1,r1`; non-zero writes
 *   4 to pool 0x0603C158 = 0x060A4CF4 in the `bra` delay slot.
 *   Otherwise 17 goes to 0x060A4CF4 and 2 to pool 0x0603C178 = 0x060A4CF6,
 *   then pool 0x0603C17C = 0x0602C84C is tail-called (`jmp @r2`) with
 *   r4 = r5 = r6 = 0 (`mov #0,r6` / `mov r6,r5` / `mov r6,r4`).  The callee
 *   reads r4, r5 and r6. */
extern void FUN_0602c84c(u32 a, u32 b, u32 c);

#define G_060A4D4A (*(vu16 *)0x060A4D4A)
#define G_060A4D08 (*(vu16 *)0x060A4D08)
#define G_060A4CF4 (*(vu16 *)0x060A4CF4)
#define G_060A4CF6 (*(vu16 *)0x060A4CF6)

void FUN_0603c0c4(void)
{
    if ((s16)G_060A4D4A > (s16)0xFF40) {
        G_060A4D4A = (u16)(G_060A4D4A - 16);
        return;
    }

    if (G_060A4D08 != 0) {
        G_060A4CF4 = 4;
        return;
    }

    G_060A4CF4 = 17;
    G_060A4CF6 = 2;
    FUN_0602c84c(0, 0, 0);
}
