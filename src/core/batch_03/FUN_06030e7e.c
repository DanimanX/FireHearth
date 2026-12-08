/* ROM 0x06030E7E */
// @func 0x06030E7E DECOMPILED
#include "sh2.h"

/* True when the 16-bit state cell at 0x060A49AC holds 2. */
u32 FUN_06030e7e(void)
{
    return *(volatile u16 *)0x060A49AC == 2;
}
