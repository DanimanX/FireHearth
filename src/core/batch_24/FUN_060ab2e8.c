/* ROM 0x060AB2E8 */
// @func 0x060AB2E8 DECOMPILED
#include "sh2.h"

/* Clears a 16-slot descriptor: the 8 bytes at +0..+7, the byte at +10 and the
 * 16 longs starting at +12.  Note the listing's store order: +8 before +7, and
 * +9 is never written; that is copied verbatim.
 *
 * The slot loop at 0x060AB318 keeps r6 as an unsigned byte (`extu.b`) and stops
 * when it reaches 16 (`cmp/ge r7,r3` with r7 = 16), addressing the longs as
 * 12 + 4 * i with `shll2` + `add`. */
void FUN_060ab2e8(u8 *p)
{
    u8 i;

    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[8] = 0;
    p[7] = 0;
    *(u16 *)(p + 10) = 0;

    for (i = 0; i < 16; i++)
        *(u32 *)(p + 12 + (u32)i * 4) = 0;
}
