/* ROM 0x060B784E */
// @func 0x060B784E DECOMPILED
#include "sh2.h"

/* Sets bits in the 16-bit cell at 0x060C4744; the argument is masked to
 * 16 bits by the `extu.w` at the top. */
void FUN_060b784e(u16 bits)
{
    *(volatile u16 *)0x060C4744 |= bits;
}
