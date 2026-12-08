/* ROM 0x060BBDD4 */
// @func 0x060BBDD4 DECOMPILED
#include "sh2.h"

/* Sum of the two words at +0x20 and +0x24; the add runs in the `rts` delay slot. */
u32 FUN_060bbdd4(u32 p)
{
    return *(u32 *)(p + 0x20) + *(u32 *)(p + 0x24);
}
