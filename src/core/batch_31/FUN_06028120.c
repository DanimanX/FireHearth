/* ROM 0x06028120 */
// @func 0x06028120 DECOMPILED
#include "sh2.h"

/* FUN_06055958 is the ROM's signed `div1` loop: divisor in r0, dividend in r1,
 * quotient returned in r0 (`div0s r2,r1` with r2 = 0 takes the sign of r1,
 * `addc r2,r1` rounds toward zero).  C cannot place arguments in r0/r1, so the
 * call below uses the ordinary order. */
extern s32 FUN_06055958(s32 divisor, s32 dividend);

/* Scales the midpoint of each axis pair and writes the two results out.
 *   For x: n = in[2] (offset 8); the 0 > n test plus `addc` add one when n is
 *   negative, then `shar` halves it -- the usual signed x/2 -- and p[0]
 *   (offset 0) is added.  That sum is the dividend for the conversion by the
 *   halfword at 0x0609CCB2 (pool 0x0602832C), and the quotient's low half is
 *   kept in a frame word.  The same is repeated with in[3] (offset 12) and
 *   p[1] (offset 4).
 *   The two frame words are then copied to the fifth argument (the caller's
 *   first stack argument: `mov.l @(8,r15),r1` after `sts.l pr` and
 *   `add #-4,r15`, so the slot at the entry stack pointer).
 *   The fourth and fifth arguments are unused here; they are declared so that
 *   the output pointer arrives on the stack, as in the original. */
#define G_0609CCB2 (*(volatile u16 *)0x0609CCB2)

void FUN_06028120(u32 *in, u32 unused2, u32 unused3, u32 unused4, u16 *out)
{
    s32 x = (s32)in[2];
    s32 y = (s32)in[3];
    u16 qx;
    u16 qy;

    x = (x + (x < 0)) >> 1;
    qx = (u16)FUN_06055958((s32)G_0609CCB2, (s32)(in[0] + (u32)x));

    y = (y + (y < 0)) >> 1;
    qy = (u16)FUN_06055958((s32)G_0609CCB2, (s32)(in[1] + (u32)y));

    out[0] = qx;
    out[1] = qy;
}
