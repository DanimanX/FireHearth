/* ROM 0x060BB394 */
// @func 0x060BB394 DECOMPILED
#include "sh2.h"

/* Records three arguments into the object and clears the word at +8; that
 * clear is in the `rts` delay slot. */
void FUN_060bb394(u32 p, u32 a, u32 b, u32 c)
{
    *(volatile u32 *)(p + 0x00) = a;
    *(volatile u32 *)(p + 0x04) = b;
    *(volatile u32 *)(p + 0x2C) = c;
    *(volatile u32 *)(p + 0x08) = 0;
}
