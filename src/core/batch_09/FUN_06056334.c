/* ROM 0x06056334 */
// @func 0x06056334 MATCHING
#include "sh2.h"

/* strcat(): advance `dst` to its terminator, then copy `src` there including
 * the NUL, returning the original dst. */
u8 *FUN_06056334(u8 *dst, const u8 *src)
{
    u8 *d = dst;
    const u8 *s = src;

    goto test;
loop:
    d++;
test:
    if (*d != 0)
        goto loop;
    while ((*d++ = *s++) != 0)
        ;
    return dst;
}
