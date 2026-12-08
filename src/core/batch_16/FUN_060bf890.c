/* ROM 0x060BF890 */
// @func 0x060BF890 DECOMPILED
#include "sh2.h"

/* Moves a block backwards, then stores one element at an offset derived from
 * the destination pointer.
 *   Arguments: r4, r5, r6 are byte pointers, r7 is a pointer, and the fifth and
 *   sixth arguments come from the frame (`mov.l @(8,r15),r1` after two pushes
 *   and `mov.l @(12,r15),r14`), so they are e and f below.
 *   count = f >> 2 (`shar` twice, arithmetic); r12 = r7 + count * 4 and
 *   r1 = e + count * 4; then, while the count stays positive, `add #-4,r1` /
 *   `add #-1,r14` / `mov.l @r1,r2` / `mov.l r2,@-r12` copy dwords downward
 *   (the store sits in the `bt/s` delay slot).  A count <= 0 skips the loop.
 *   Then r14 = *(u32 *)(r4 + 112) + r7 (`add r7,r14` in the `bt/s` delay
 *   slot), and the store runs only when r7 equals *(u32 *)(r5 + 32) or
 *   *(u32 *)(r5 + 116):
 *     `mov #38,r0` / `mov.b @(r0,r6),r0` == 16 -> `add #-2,r14`, `mov.w @r7`
 *     copied with `mov.w r2,@r14`
 *     otherwise                                -> `add #-1,r14`, `mov.b @r7`
 *     copied with `mov.b r2,@r14`
 * r0 is not set for a return. */
void FUN_060bf890(u8 *a, u8 *b, u8 *c, u8 *d, u32 e, u32 f)
{
    s32 count;
    u32 *src;
    u32 *dst;
    u32 at;

    count = (s32)f >> 2;
    src = (u32 *)(e + (u32)count * 4);
    dst = (u32 *)((u32)d + (u32)count * 4);

    while (count > 0) {
        src--;
        count--;
        dst--;
        *dst = *src;
    }

    at = sh2_rd32((u32)a + 112) + (u32)d;
    if ((u32)d == sh2_rd32((u32)b + 32) || (u32)d == sh2_rd32((u32)b + 116)) {
        if (sh2_rd8((u32)c + 38) == 16)
            sh2_wr16(at - 2, sh2_rd16((u32)d));
        else
            sh2_wr8(at - 1, sh2_rd8((u32)d));
    }
}
