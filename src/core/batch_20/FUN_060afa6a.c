/* ROM 0x060AFA6A */
// @func 0x060AFA6A DECOMPILED
#include "sh2.h"

/* Walks the singly linked list whose head is stored at 0x060C3C58 (the link
 * is the first word of each node) and summarises it.
 *
 *   sum  = 0;  best = 0;                    (r1, r7)
 *   for (node = *(u32 *)0x060C3C58; node != 0; node = *(u32 *)node) {
 *       c = (s16)*(u16 *)(node + 4);        (`mov.w @(4,r5),r0`)
 *       if ((u16)best < (u16)c) best = c;   (`extu.w` both, `cmp/ge` with
 *                                            the branch taken when best >= c)
 *       sum += c;                           (`add r6,r1`, in the `bt/s`
 *                                            delay slot, so it runs on every
 *                                            iteration)
 *   }
 *
 * The eight words written to the caller's buffer are:
 *   +0  *(u16 *)0x060C3C1C      +2  *(u16 *)0x060C3C20
 *   +4  *(u16 *)0x060C3C24      +6  *(u16 *)0x060C3BE6
 *   +8  *(u16 *)0x060C3BEA      +10 *(u16 *)0x060C3BEE
 *   +12 sum                     +14 best
 * The last byte store of the summary list (+14) is in the `rts` delay slot. */
void FUN_060afa6a(u16 *out)
{
    u32 node;
    s32 sum;
    s32 best;
    s16 c;

    sum = 0;
    best = 0;

    node = *(volatile u32 *)0x060C3C58;
    while (node != 0) {
        c = (s16)*(volatile u16 *)(node + 4);
        if ((u16)best < (u16)c)
            best = c;
        sum = sum + c;
        node = *(volatile u32 *)node;
    }

    out[6] = (u16)sum;
    out[7] = (u16)best;
    out[0] = *(volatile u16 *)0x060C3C1C;
    out[1] = *(volatile u16 *)0x060C3C20;
    out[2] = *(volatile u16 *)0x060C3C24;
    out[3] = *(volatile u16 *)0x060C3BE6;
    out[4] = *(volatile u16 *)0x060C3BEA;
    out[5] = *(volatile u16 *)0x060C3BEE;
}
