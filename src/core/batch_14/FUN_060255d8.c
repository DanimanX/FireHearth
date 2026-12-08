/* ROM 0x060255D8 */
// @func 0x060255D8 DECOMPILED
#include "sh2.h"

/* Indexed table access.  The byte at +0x10C selects an 8-byte record inside
 * the table whose base is the long at +0x108 (shll/shl2 = index*8), and the
 * record's two longs are copied to +0xFC and +0x100.
 *   mov.w 0x10C,r0 / mov.b @(r0,r4),r3 / extu.b / shll / shll2
 *   add #-4,r0 -> +0x108 (table base), add #-12,r0 -> +0xFC (first store)
 *   mov.l @(4,r3),r1 / add #-8,r0 -> +0x100 (second store)
 * 0x10C comes from the pool because it exceeds the 8-bit immediate range. */
void FUN_060255d8(u8 *obj)
{
    u32 idx = *(volatile u8 *)(obj + 0x10c);
    u32 base = *(volatile u32 *)(obj + 0x108);

    *(volatile u32 *)(obj + 0xfc) = *(volatile u32 *)(base + idx * 8);
    *(volatile u32 *)(obj + 0x100) = *(volatile u32 *)(base + idx * 8 + 4);
}
