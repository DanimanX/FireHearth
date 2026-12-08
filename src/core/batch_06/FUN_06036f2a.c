/* ROM 0x06036F2A */
// @func 0x06036F2A DECOMPILED
#include "sh2.h"

/* Decrements the u16 state/count at 0x060A4BDC and dispatches through the
 * 32-bit jump table at 0x06074650 (first entry = 0x06036FFC) indexed by the
 * long at 0x060A4B30. */
#define G_060A4BDC (*(volatile u16 *)0x060A4BDC)
#define G_060A4B30 (*(volatile u32 *)0x060A4B30)

typedef void (*fn_06036f2a)(void);
#define JT_06074650 ((fn_06036f2a *)0x06074650u)

void FUN_06036f2a(void)
{
    G_060A4BDC = (u16)(G_060A4BDC - 1);
    JT_06074650[G_060A4B30]();      /* tail jump, `nop` in the delay slot */
}
