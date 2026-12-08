/* ROM 0x0603BDF4 */
// @func 0x0603BDF4 DECOMPILED
#include "sh2.h"

/* Builds an eight-word rectangle descriptor from the four 16-bit arguments in
 * r4-r7 plus a word taken from the caller's stack, then hands it to
 * FUN_060b0940.
 *
 * Evidence:
 *   frame: `add #-20,r15`, the descriptor is at sp+4..sp+19 (eight `mov.w`
 *   stores placed through a sp+4 / sp+8 / sp+12 pointer), sp+0 is a scratch
 *   pointer slot.
 *   Stores, in order: sp+4 = r4, sp+6 = r6, sp+8 = r5, sp+10 = r6, sp+12 = r5,
 *   sp+14 = r7, sp+16 = r4, sp+18 = r7.
 *   `mov.w 0x603beee,r6` = 0x0080 (128) and `mov.w 0x603bef0,r4` = 0x03BF
 *   (959) are the first and third outgoing arguments; r7 gets pool
 *   0x0603BEF4 = 0x0000FFFF and r5 = 0.
 *   Three words are pushed: 0x0000FFFF, the descriptor pointer (r14 = sp+4)
 *   and finally r0, so the callee sees (959, 0, 128, 0xFFFF, sum, rect,
 *   0xFFFF).
 *   `mov #38,r0` / `mov.w @(r0,r15),r0` with r15 = sp-8 (two pushes so far)
 *   reads the word at sp+30, i.e. the low half of the caller's 32-bit stack
 *   argument at sp+28; `mov.w @r1` on pool 0x0603BEF8 = 0x060A4CC8 is the work
 *   word, and `add r2,r0` forms the sum. The fifth parameter is therefore the
 *   word the caller pushes, read as a 16-bit quantity; it is declared s32 and
 *   truncated, matching the `mov.w` (sign-extending) load.
 *   `add #32,r15` before the epilogue discards the frame and the three pushes.
 *   The routine returns nothing (r0 holds the callee's result, unused). */
extern void FUN_060b0940(u32 a, u32 b, u32 c, u32 d, u32 e, const u16 *rect,
                         u32 f);

#define G_060A4CC8 (*(volatile s16 *)0x060A4CC8)

void FUN_0603bdf4(u16 x, u16 y, u16 w, u16 h, s32 extra)
{
    u16 rect[8];
    s32 sum;

    rect[0] = x;
    rect[1] = w;
    rect[2] = y;
    rect[3] = w;
    rect[4] = y;
    rect[5] = h;
    rect[6] = x;
    rect[7] = h;

    sum = (s16)extra + G_060A4CC8;

    FUN_060b0940(0x03BF, 0, 0x80, 0xFFFFu, (u32)sum, rect, 0xFFFFu);
}
