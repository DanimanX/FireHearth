/* ROM 0x0601A6C8 */
// @func 0x0601A6C8 DECOMPILED
#include "sh2.h"

/* Fills a 16-byte stack record with the eight half-words derived from the
 * four arguments, then hands it to FUN_0600B03A4.
 *   sp -= 16 (`add #-16,r15`), r14 = r15, r1 = r14:
 *     *(u16 *)(f+0)  = (u16)arg1   (`mov.w r4,@r1`)
 *     *(u16 *)(f+2)  = (u16)arg2   (`mov.w r0,@(2,r1)`, r0 = r5 from entry)
 *     *(u16 *)(f+4)  = (u16)arg3   (`mov.w r6,@r4`)
 *     *(u16 *)(f+6)  = (u16)arg2   (reloaded from f+2)
 *     *(u16 *)(f+8)  = (u16)arg3   (r5 = f+8)
 *     *(u16 *)(f+10) = (u16)arg4   (r0 = r7)
 *     *(u16 *)(f+12) = (u16)arg1   (reloaded from f+0)
 *     *(u16 *)(f+14) = (u16)arg4   (reloaded from f+10)
 *   then `mov.l r3,@-r15` with r3 = 0x0000FFFF (pool 0x0601A744) pushes the
 *   fifth argument of FUN_0600B03A4 (pool 0x0601A748), whose other arguments
 *   are the word literals at 0x0601A738 = 0x03C1 (r4), 0x0601A736 = 0x00C0
 *   (r5) and 0x0601A734 = 0x53F0 (r6), plus r7 = f (`mov r1,r7` in the jsr
 *   delay slot).  `add #20,r15` balances the frame plus the push. */
extern void FUN_060b03a4(u32 a, u32 b, u32 c, u32 d, u32 e);

void FUN_0601a6c8(u32 a, u32 b, u32 c, u32 d)
{
    u16 f[8];

    f[0] = (u16)a;
    f[1] = (u16)b;
    f[2] = (u16)c;
    f[3] = (u16)b;
    f[4] = (u16)c;
    f[5] = (u16)d;
    f[6] = (u16)a;
    f[7] = (u16)d;

    FUN_060b03a4(0x03C1, 0x00C0, 0x53F0, (u32)f, 0xFFFF);
}
