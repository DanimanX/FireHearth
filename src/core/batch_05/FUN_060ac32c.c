/* ROM 0x060AC32C */
// @func 0x060AC32C DECOMPILED
#include "sh2.h"

/* One-shot flag: if the halfword in High Work RAM is zero it is set to one.
 * Not atomic (load, test, store through a plain word), so semantically a
 * "already initialised?" latch. */
#define G_060C54D8 (*(volatile u16 *)0x060C54D8)

void FUN_060ac32c(void)
{
    u16 v = G_060C54D8;

    if (v == 0)
        G_060C54D8 = 1;
}
