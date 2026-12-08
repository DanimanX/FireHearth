/* ROM 0x0605638C */
// @func 0x0605638C DECOMPILED
#include "sh2.h"

/* strncmp-style compare of two byte strings that returns the difference of
 * the last compared bytes.  A zero count returns 0 immediately (`rts` + `mov
 * #0,r0`).  r7 is a copy of the second pointer (`mov r5,r7` in the bf/s delay
 * slot); each pass tests `i < n` first (`cmp/hs`), then reads `mov.b @r4+` and
 * `mov.b @r7+`, stops on a mismatch, stops on a NUL in the first string
 * (`mov.b @r2,r3` with r2 = r4-1), and increments the counter at the bottom.
 * The epilogue steps both pointers back one and returns
 * `extu.b(p[-1]) - extu.b(q[-1])`. */
s32 FUN_0605638c(const u8 *a, const u8 *b, u32 n)
{
    const u8 *p = a;
    const u8 *q = b;
    u32 i = 0;

    if (n == 0)
        return 0;
    while (i < n) {
        if (*p != *q) {
            p++;
            q++;
            break;
        }
        p++;
        q++;
        if (*(p - 1) == 0)
            break;
        i++;
    }
    return (s32)*(p - 1) - (s32)*(q - 1);
}
