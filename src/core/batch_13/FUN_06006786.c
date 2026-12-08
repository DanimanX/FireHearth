/* ROM 0x06006786 */
// @func 0x06006786 DECOMPILED
#include "sh2.h"

/* Maps a 32-bit address to a memory-space id: 1 for the 0x06000000
 * (High Work RAM) window, 2 for the 0x00200000 (Low Work RAM) window, 0
 * otherwise. The address is first masked to 28 bits (0x0FFFFFFF). Both
 * bounds are inclusive-lower / exclusive-upper. */
u32 FUN_06006786(u32 addr)
{
    u32 a = addr & 0x0FFFFFFF;

    if (a >= 0x06000000 && a < 0x06100000)
        return 1;
    if (a >= 0x0023E000 && a < 0x00263800)
        return 2;
    return 0;
}
