/* ROM 0x0603B160 */
// @func 0x0603B160 DECOMPILED
#include "sh2.h"

/* Per-frame dispatch on the state halfword at 0x060A4CF6 (loaded with mov.w,
 * zero-extended by extu.w).  States 0..5 call one routine each; state 6 and
 * every other value fall through.  All paths converge on the epilogue, which
 * tail-calls FUN_0603c91c (`jmp @r1` with `lds.l @r15+,pr` in the delay
 * slot), so the callee's r0 is what the caller of this function sees; the
 * callees are declared void because nothing here uses their results. */
extern void FUN_0603c9f4(void);
extern void FUN_0603ce14(void);
extern void FUN_0603cf78(void);
extern void FUN_0603d098(void);
extern void FUN_0603d2ec(void);
extern void FUN_0603d54c(void);
extern void FUN_0603c91c(void);

#define G_060A4CF6 (*(const volatile u16 *)0x060A4CF6)

void FUN_0603b160(void)
{
    switch (G_060A4CF6) {
    case 0: FUN_0603c9f4(); break;
    case 1: FUN_0603ce14(); break;
    case 2: FUN_0603cf78(); break;
    case 3: FUN_0603d098(); break;
    case 4: FUN_0603d2ec(); break;
    case 5: FUN_0603d54c(); break;
    default: break;
    }

    FUN_0603c91c();
}
