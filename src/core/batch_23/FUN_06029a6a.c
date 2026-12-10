/* ROM 0x06029A6A */
// @func 0x06029A6A DECOMPILED
#include "sh2.h"

/* Masked 4-bit field write into a 16-bit cell addressed by the first two
 * arguments:
 *
 *   tmp[0] = *(u32 *)0x060A7DB4;            (two word copies to the frame:
 *   tmp[1] = *(u32 *)0x060A7DB8;             `mov.l @r3,r1` / `mov.l r1,@r2`,
 *                                             then the +4 word)
 *   dst = p + 2 * (a + (b > 3 ? 0 : 1));    (`mov #3,r2` / `cmp/gt` / `bf/s`
 *                                             sets r0 = 1 when b <= 3, else 0
 *                                             via `bra` + `mov #0,r0`; the
 *                                             `exts.w r4` for a runs in the
 *                                             branch delay slot)
 *   mask  = ((u16 *)tmp)[b & 3];            (`and #3` / `shll` / `mov.w
 *                                             @(r0,r3)`)
 *   shift = (b & 3) * 4;                    (`mov r5,r1` / `shll2 r1` in the
 *                                             jsr delay slot)
 *   *dst = (*dst & mask) | ((u16)c << shift);
 *
 * The shift is done by the ROM helper FUN_06055db0, which takes the value in
 * r0 and the count in r1 - a convention C cannot express - so the shift is
 * written inline (same approach as FUN_0601db64). `a`/`b` are sign-extended
 * words, `c` is zero-extended (`extu.w r6`). Nothing is returned. */
#define G_060A7DB4 (*(volatile u32 *)0x060A7DB4)
#define G_060A7DB8 (*(volatile u32 *)0x060A7DB8)

void FUN_06029a6a(s16 a, s16 b, u16 c, u16 *p)
{
    union {
        u32 w[2];
        u16 h[4];
    } tmp;
    u16 *dst;
    u16 mask;
    u32 shift;

    tmp.w[0] = G_060A7DB4;
    tmp.w[1] = G_060A7DB8;

    dst = (u16 *)((u8 *)p + (s32)(a + (b > 3 ? 0 : 1)) * 2);

    mask = tmp.h[b & 3];
    shift = (u32)(b & 3) * 4;

    *dst = (u16)((*dst & mask) | (u16)((u32)c << shift));
}
