/* ROM 0x060B21E6 */
// @func 0x060B21E6 DECOMPILED
#include "sh2.h"

/* 5*x + 0x3573, stored back and returned (x5 is shll2+add). */
#define G_060C5548 (*(volatile u32 *)0x060C5548)
#define K_060B21FA 0x3573u

u32 FUN_060b21e6(void)
{
    u32 v = G_060C5548 * 5 + K_060B21FA;

    G_060C5548 = v;
    return v;
}
