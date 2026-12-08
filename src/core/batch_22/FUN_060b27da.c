/* ROM 0x060B27DA */
// @func 0x060B27DA DECOMPILED
#include "sh2.h"

/* Expands the 3-byte entry selected by the word at the head of `src` into
 * `dst`:
 *   type 1 -> { src[5] | 0x80, src[6], src[7] }
 *   type 2 -> { 0, src[4], src[5] }
 *   type 3 -> the 3 constant bytes at 0x060C58BF
 *   type 0 and anything else -> the 3 constant bytes at 0x060C58BC
 *
 * Evidence:
 *   `mov.l @r4,r0` (in the `bra 0x60B2840` delay slot) reads the type word,
 *   tested with `cmp/eq` against 0, 1, 2 and 3 at 0x60B2840-0x60B284E.
 *   Type 1 (@0x60B27EC): r0 = r4+4, `mov.b @(1,r0)` -> `extu.b` / `or #128` /
 *   `extu.b` -> dst[0]; `mov.b @(2,r3)` -> dst[1]; `mov.b @(3,r3)` -> dst[2]
 *   (stored in the `bra` delay slot at 0x60B280C).
 *   Type 2 (@0x60B27E0): `mov #0,r2` -> dst[0]; `mov.b @(4,r4)` -> dst[1];
 *   `mov.b @(5,r4)` -> dst[2].
 *   Types 0/3 (@0x60B281C / @0x60B280E) call pool 0x060B2838 = 0x06055CF4,
 *   the r0/r1/r2 byte-copy helper, with r0 = 3 (`mov #3,r0` in the jsr delay
 *   slot), r1 = r5 (dst) and r2 = pool 0x060B283C = 0x060C58BC or pool
 *   0x060B2834 = 0x060C58BF.
 *   The epilogue is `lds.l @r15+,pr` / `rts` / `nop`; nothing is returned. */
extern void FUN_06055cf4(u32 count, u8 *dst, const void *src);

void FUN_060b27da(const u8 *src, u8 *dst)
{
    switch (*(const u32 *)src) {
    case 1:
        dst[0] = (u8)(src[5] | 0x80);
        dst[1] = src[6];
        dst[2] = src[7];
        break;
    case 2:
        dst[0] = 0;
        dst[1] = src[4];
        dst[2] = src[5];
        break;
    case 3:
        FUN_06055cf4(3, dst, (const void *)0x060C58BF);
        break;
    case 0:
    default:
        FUN_06055cf4(3, dst, (const void *)0x060C58BC);
        break;
    }
}
