/* ROM 0x06036808 */
// @func 0x06036808 DECOMPILED
#include "sh2.h"

extern void FUN_06036864(void);
extern void FUN_06036f2a(void);
extern void FUN_06038114(void);
extern void FUN_060aeb48(void);
extern void mkr_soft_reset(void);

/* Runs the frame loop until the driver clears the flag it sets here.
 *   pool[0x06036850] = 0x060A4B2C  loop flag (r13), set to 1 in the `bra`
 *                                  delay slot before the first test
 *   pool[0x06036854] = 0x060AEB48  the per-frame wait helper (r14, `jsr @r14`)
 *   pool[0x06036858] = 0x06038114  called once per pass
 *   pool[0x0603685C] = 0x060A13D2  status word polled by the second loop
 *   pool[0x06036860] = 0x060044A8  tail `jmp @r2` after the prologue is undone
 *   mov.w 0x0603684E (16-bit) = 0x0080  wait condition
 * Loop 1 (0x0603682C): `mov.l @r13,r0` / `tst` / `bf` back to the body, so the
 * body runs while the flag is non-zero.  Loop 2 (0x06036836) re-entered at the
 * `jsr @r14`, testing the status word with `tst` after each wait. */
#define G_060A13D2 (*(u16 *)0x060A13D2)
#define G_060A4B2C (*(u32 *)0x060A4B2C)

void FUN_06036808(void)
{
    FUN_06036864();
    G_060A4B2C = 1;

    while (G_060A4B2C != 0) {
        FUN_06036f2a();
        FUN_06038114();
        FUN_060aeb48();
    }

    while ((G_060A13D2 & sh2_rd16(0x0603684E)) == 0)
        FUN_060aeb48();

    mkr_soft_reset();
}
