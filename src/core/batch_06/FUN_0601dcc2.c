/* ROM 0x0601DCC2 */
// @func 0x0601DCC2 DECOMPILED
#include "sh2.h"

/* True when the +0x24 pointer is null and the state byte at +0x0C is 1.
 * Both tests branch to one shared `return 0` in the ROM. */
u32 FUN_0601dcc2(u8 *a0)
{
    if (*(u32 *)(a0 + 0x24) != 0)
        return 0;
    return a0[0x0C] == 1;
}
