/* ROM 0x060AC318 */
// @func 0x060AC318 DECOMPILED
#include "sh2.h"

#define G_060C54D8 (*(volatile u16 *)0x060C54D8)
#define G_060C54D4 (*(volatile u32 *)0x060C54D4)

void FUN_060ac318(u32 a0)
{
    if (G_060C54D8 == 1)
        G_060C54D8 = 0;
    G_060C54D4 = a0;       /* storer in the rts delay slot */
}
