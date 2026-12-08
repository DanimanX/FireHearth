/* ROM 0x0600CA10 */
// @func 0x0600CA10 DECOMPILED
#include "sh2.h"

/* Rectangle/point test on 16.16 world coordinates.
 *
 * The two candidates come from p+28 and p+32, are offset by the camera origin
 * in High Work RAM (0x060A1458 / 0x060A145C), rounded (+0x8000) and reduced
 * to the 16-bit screen value by a logical >>16 followed by exts.w.  Those two
 * coordinates are then tested against the bounds in r5/r7 (for the p+28 one)
 * and r6 plus the first stack halfword (for the p+32 one); r0 = 1 only when
 * both fall inside, otherwise 0.
 *
 * Signature: r4 = p, r5 = first lower bound, r6 = second lower bound, r7 =
 * p+28 upper bound.  The p+32 upper bound is a stack halfword: the frame is
 * only 8 bytes (`add #-8,r15`, no register saves), so `mov.w @(10,r15)`
 * reads the low half of the caller's first pushed argument word (its caller
 * at 0x0601D588 pushes 224 = 0xE0 there).  Declared here as the 16-bit
 * parameter `y1`, which is also the comparison the listing does (signed,
 * after sign-extending the load). */
extern s32 FUN_0600ca10(u32 *p, s16 x0, s16 y0, s16 x1, s16 y1);

#define G_060A1458 (*(volatile u32 *)0x060A1458)
#define G_060A145C (*(volatile u32 *)0x060A145C)

s32 FUN_0600ca10(u32 *p, s16 x0, s16 y0, s16 x1, s16 y1)
{
    s16 cx;
    s16 cy;

    cx = (s16)((u32)(p[7] - G_060A1458 + 0x8000u) >> 16);
    cy = (s16)((u32)(p[8] - G_060A145C + 0x8000u) >> 16);

    if (cx < x0)
        return 0;
    if (cx > x1)
        return 0;
    if (cy < y0)
        return 0;
    if (cy > y1)
        return 0;
    return 1;
}
