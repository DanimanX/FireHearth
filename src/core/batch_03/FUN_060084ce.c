/* ROM 0x060084CE */
// @func 0x060084CE DECOMPILED
#include "sh2.h"

/* Reads the signed byte at p+0x61 and uses it as an index into the 32-bit
 * table at 0x060A4828 (index scaled by 4 = one word per entry). */
u32 FUN_060084ce(u8 *p)
{
    return ((volatile u32 *)0x060A4828)[*(s8 *)(p + 0x61)];
}
