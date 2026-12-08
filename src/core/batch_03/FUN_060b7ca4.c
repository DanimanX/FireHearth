/* ROM 0x060B7CA4 */
// @func 0x060B7CA4 DECOMPILED
#include "sh2.h"

/* Publishes two words into consecutive High Work RAM cells; the second store
 * is in the `rts` delay slot. */
void FUN_060b7ca4(u32 a, u32 b)
{
    *(volatile u32 *)0x060C5574 = a;
    *(volatile u32 *)0x060C5578 = b;
}
