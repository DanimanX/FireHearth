/* ROM 0x060B5AE2 */
// @func 0x060B5AE2 DECOMPILED
#include "sh2.h"

/* The original adds 12 to r4 and indexes with r0 = 76 (`@(r0,r4)`), i.e. it
 * reads the word at p + 0x58. */
u32 FUN_060b5ae2(u32 p)
{
    return *(u32 *)(p + 0x58);
}
