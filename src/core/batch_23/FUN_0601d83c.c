/* ROM 0x0601D83C */
// @func 0x0601D83C DECOMPILED
#include "sh2.h"

/* Fills three bytes of the record at 0x0605E1C4 from a signed-byte table at
 * 0x060A7840, all three indices derived from the 16-bit argument:
 *
 *   v = (s16)arg;                                   (`exts.w r4,r7`)
 *   idx = v / 0x100;                                (signed divide by 256,
 *       `cmp/pz` + `add #0xFF` + eight `shar`; the 0xFF comes from the pool
 *       word at 0x0601D8F4, the 256 itself is not loaded again here)
 *   g[2] = *(s8 *)(0x060A7840 + idx);               (`mov.b @(r0,r6),r0` then
 *                                                    `mov.b r0,@(2,r5)`)
 *
 * The next two indices go through the ROM's division helpers, which take the
 * dividend in r1 and the divisor in r0 and return the quotient in r0
 * (div0s/div1 cores at 0x06055958 and 0x06055AB4):
 *
 *   q = FUN_06055958(r1 = v, r0 = 16);              (unsigned: r0 is loaded
 *                                                    with 16 in the delay slot)
 *   g[3] = *(s8 *)(0x060A7840 + (s32)q / 16);       (FUN_06055ab4, signed;
 *                                                    r1 = q, r0 = 16 again)
 *   g[4] = *(s8 *)(0x060A7840 + (v / 0x100) / 16);  (FUN_06055ab4 called with
 *                                                    r1 = v and r0 = the pool
 *                                                    word 0x0601D8F6 = 0x0100,
 *                                                    then a second time with
 *                                                    r1 = quotient, r0 = 16)
 *   return (u8 *)0x0605E1C4;                        (`mov r5,r0`)
 *
 * A C call cannot place arguments in r0/r1, so the divisions are written
 * inline; the quotients - and therefore the loads - are identical. The two
 * pool words live at 0x0601D8F4 (0x00FF) and 0x0601D8F6 (0x0100). */
u8 *FUN_0601d83c(s16 v)
{
    volatile u8 *g = (volatile u8 *)0x0605E1C4;
    s32 i;
    u32 q;

    i = v / 0x100;
    g[2] = (u8)*(volatile s8 *)(0x060A7840 + i);

    q = (u32)v / 16u;
    i = (s32)q / 16;
    g[3] = (u8)*(volatile s8 *)(0x060A7840 + i);

    i = v / 0x100;
    i = i / 16;
    g[4] = (u8)*(volatile s8 *)(0x060A7840 + i);

    return (u8 *)g;
}
