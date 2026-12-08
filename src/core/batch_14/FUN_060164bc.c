/* ROM 0x060164BC */
// @func 0x060164BC DECOMPILED
#include "sh2.h"

extern void FUN_06039390(void);

#define G_060A48F3 (*(volatile u8 *)0x060A48F3)
#define G_060A481C (*(volatile u8 **)0x060A481C)
#define G_060A4818 (*(volatile u16 *)0x060A4818)
#define G_060BFBC4 (*(volatile u16 *)0x060BFBC4)

/* Gate for the "mode 1" path: the flag byte must be clear, the current object
 * (pointer stored at 0x060A481C) must be in mode 1, and the two 16-bit masks
 * must overlap (`tst`, i.e. bt skips).  Then the routine leaves through
 * `jmp @r1` at another function's entry - a tail call that sets up no
 * arguments, so whatever the caller left in r4-r7 is forwarded. */
void FUN_060164bc(void)
{
    if (G_060A48F3 == 0 &&
        *(volatile u8 *)(G_060A481C + 0x0c) == 1 &&
        (G_060A4818 & G_060BFBC4) != 0)
        FUN_06039390();
}
