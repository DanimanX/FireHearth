/* ROM 0x060B5BC4 */
// @func 0x060B5BC4 DECOMPILED
#include "sh2.h"

/* Programs one channel of the SCU DMA block at 0x25FE0000.
 *
 * Evidence:
 *   The channel stride is `arg2 * 32` (`shll2`, `shll2`, `shll`, built in r3
 *   for the first two stores and in r6 for the rest).
 *   `mov #1,r6` / `mov.l @(36,r4),r3` / `and r6,r3` / `cmp/eq r6,r3` gates the
 *   store of src[0] on bit 0 of the word at src+36; the same with 2 gates
 *   src[1].
 *   The register addresses come from four pool longwords: 0x060B5C60 =
 *   0x25FE0000, 0x060B5C64 = 0x25FE0004, 0x060B5C68 = 0x25FE0008, followed by
 *   `add #4,r0` -> 0x25FE000C and `add #8,r0` -> 0x25FE0014.
 *   The values are src[2]; src[3] | src[4]; and
 *   `(src[6] << 16) | src[5] | (src[7] << 8) | src[8]` (shll16 / or / shll8 /
 *   or / or), whose store sits in the rts delay slot. */
void FUN_060b5bc4(const u32 *src, u32 chan)
{
    u32 off = chan * 32;
    u32 v;

    if ((src[9] & 1) == 1)
        *(vu32 *)(0x25FE0000 + off) = src[0];

    if ((src[9] & 2) == 2)
        *(vu32 *)(0x25FE0004 + off) = src[1];

    *(vu32 *)(0x25FE0008 + off) = src[2];
    *(vu32 *)(0x25FE000C + off) = src[3] | src[4];

    v = (src[6] << 16) | src[5] | (src[7] << 8) | src[8];
    *(vu32 *)(0x25FE0014 + off) = v;
}
