/* ROM 0x0601DC50 */
// @func 0x0601DC50 DECOMPILED
#include "sh2.h"

/* Byte swap at p+0xE8: the old value is read with `mov.b` (sign-extended)
 * and returned, the new one is stored at the same address. The 0xE8 offset
 * is the word the function loads from its own literal pool. */
s32 FUN_0601dc50(u32 p, u8 v)
{
    s8 old = *(volatile s8 *)(p + 0xE8);

    *(volatile u8 *)(p + 0xE8) = v;
    return old;
}
