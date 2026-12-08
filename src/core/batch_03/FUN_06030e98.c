/* ROM 0x06030E98 */
// @func 0x06030E98 DECOMPILED
#include "sh2.h"

/* True when the 16-bit state cell at 0x060A49AC is zero. `tst` with the
 * value against itself is what the compiler emits for a == 0 test. */
u32 FUN_06030e98(void)
{
    return *(volatile u16 *)0x060A49AC == 0;
}
