/* ROM 0x06055FBC */
// @func 0x06055FBC DECOMPILED
#include "sh2.h"

/* memset-shaped helper: writes `c` to `n` bytes at `p` and returns the
 * original pointer. The count is unsigned (`cmp/hs`), a zero count writes
 * nothing, and r0 is loaded with the base pointer in the `bt/s` delay slot
 * and again after the loop. This is the same routine family as the fill
 * helpers around it (SHC runtime support). */
u8 *FUN_06055fbc(u8 *p, u8 c, u32 n)
{
    u32 i = 0;
    u8 *q = p;

    while (i < n) {
        *q = c;
        i++;
        q++;
    }
    return p;
}
