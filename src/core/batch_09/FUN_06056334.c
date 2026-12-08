/* ROM 0x06056334 */
// @func 0x06056334 DECOMPILED
#include "sh2.h"

/* strcat(): advance `dst` to its terminator, then copy `src` there including
 * the NUL.  The original writes then tests (`extu.b`/`tst` after the store), so
 * the copy is a do-while; it returns the original dst. */
u8 *FUN_06056334(u8 *dst, const u8 *src)
{
    u8 *d = dst;
    const u8 *s = src;
    u8 c;

    while (*d != 0)
        d++;
    do {
        c = *s++;
        *d++ = c;
    } while (c != 0);
    return dst;
}
