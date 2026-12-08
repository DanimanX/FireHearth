/* ROM 0x060567A4 */
// @func 0x060567A4 DECOMPILED
#include "sh2.h"

/* strlcpy-shaped copy: copies from src to dst while the source byte is
 * non-zero and fewer than `max` bytes have been written, then pads the rest
 * of the buffer with zeros up to `max`. Returns dst.
 *
 * The loop condition is checked before the first load (`bra` into the test),
 * and the padding loop uses `bf/s` with the pointer bump in the delay slot,
 * so a byte is always written before the bound is re-tested. */
char *FUN_060567a4(char *dst, const char *src, u32 max)
{
    char *d = dst;
    const char *s = src;
    u32 n = 0;

    while (n < max) {
        char c = *s;
        if (c == 0)
            break;
        s++;
        n++;
        *d++ = c;
    }
    while (n < max) {
        n++;
        *d++ = 0;
    }
    return dst;
}
