/* ROM 0x06055F78 */
// @func 0x06055F78 DECOMPILED
#include "sh2.h"

/* Byte-block move with overlap handling, returning the destination.
 *
 *   cmp/eq r5,r4 / bt 0x06055FB6    -> dst == src: return dst
 *   cmp/hs r5,r4 / bt/s 0x06055F9C  -> unsigned dst >= src -> backwards copy
 *                                      (delay: `mov #0,r7`, i = 0)
 * Forward copy (dst < src):
 *   mov r4,r1 (d) / mov r5,r0 (s)
 *   cmp/hs r6,r7 / bt exit          -> n == 0: return
 *   loop: mov.b @r0+,r3 / add #1,r5 / mov.b r3,@r1
 *         cmp/hs r6,r5 / bf/s loop  (delay: add #1,r1)
 * Backwards copy:
 *   r1 = dst + n, r0 = src + n
 *   cmp/hs r6,r7 / bt exit          -> n == 0: return
 *   loop: add #-1,r0 / mov.b @r0,r3 / add #1,r5
 *         cmp/hs r6,r5 / bf/s loop  (delay: mov.b r3,@-r1)
 * Both loops count with r5 and stop once i >= n; `rts` returns `mov r4,r0`,
 * i.e. the unmodified destination pointer. */
u8 *FUN_06055f78(u8 *dst, u8 *src, u32 n)
{
    u8 *d = dst;
    u8 *s = src;
    u32 i;

    if (d == s)
        return dst;
    if ((u32)d < (u32)s) {
        i = 0;
        if (n == 0)
            return dst;
        do {
            u8 b = *s++;

            i++;
            *d = b;
            d++;
        } while (i < n);
    } else {
        u8 *end = d + n;

        s = s + n;
        i = 0;
        if (n == 0)
            return dst;
        do {
            u8 b;

            s--;
            b = *s;
            i++;
            end--;
            *end = b;
        } while (i < n);
    }
    return dst;
}
