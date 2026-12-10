/* ROM 0x060BB2F0 */
// @func 0x060BB2F0 DECOMPILED
#include "sh2.h"

/* Copies the big-endian bytes of the word at *src into dst[0..n-1].
 * The ROM keeps the word in a 4-byte stack slot and walks it byte by byte
 *   mov.l @r6,r2 ; mov.l r2,@r15 ; mov.b @(r0,r5),r3 ; mov.b r3,@r7
 * so only the first four bytes are defined; n larger than 4 would read past
 * the slot exactly as the original does. */
void FUN_060bb2f0(s32 n, u8 *dst, const u32 *src)
{
    u32 word;
    s32 i;

    if (n > 0) {
        u8 *d = dst;

        word = *src;
        for (i = 0; i < n; i++)
            *d++ = ((const u8 *)&word)[i];
    }
}
