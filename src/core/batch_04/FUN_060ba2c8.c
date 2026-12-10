/* ROM 0x060BA2C8 */
// @func 0x060BA2C8 DECOMPILED
#include "sh2.h"

/* Address of element `index` in an array of 12-byte records, plus a byte
 * offset: `r0 = r4<<2` (x4), `r3 = r4<<2` then `shll r3` (x8), `add r3,r0`
 * (x12), and `add r5,r0` in the delay slot of `rts`. Exactly value*0xc + value2,
 * with no masking, so the index has no table bound. */
u32 FUN_060ba2c8(u32 index, u32 offset)
{
    return (index << 2) + (index << 3) + offset;
}
