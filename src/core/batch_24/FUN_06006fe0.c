/* ROM 0x06006FE0 */
// @func 0x06006FE0 DECOMPILED
#include "sh2.h"

/* Rebuilds two 1024-halfword tables from the master table at 0x0608F0A8 and
 * initialises the control block at 0x060908A8.
 *
 * First loop (pool literals 0x06007124 = 0x060900A8 and 0x06007128 =
 * 0x0608F0A8): copies 2 words per iteration while r7, incremented by 2 each
 * time, stays below the pool word 0x0600711E = 0x0400, i.e. all 1024
 * halfwords of the source.
 *
 * Second loop (pool literal 0x0600712C = 0x0608F8A8): same copy but every
 * halfword is masked with the pool word 0x06007120 = 0x7FFF, and the counter
 * r13 is compared against the same 0x0400 limit.
 *
 * Tail: at 0x060908A8 (pool 0x06007130) the longs at +8 and +12 are set to 0
 * and 1 and the four halfwords at +0/+2/+4/+6 are cleared. */
void FUN_06006fe0(void)
{
    u16 *src = (u16 *)0x0608F0A8;
    u16 *dst = (u16 *)0x060900A8;
    u16 *msk = (u16 *)0x0608F8A8;
    s32 i;

    for (i = 0; i < 1024; i += 2) {
        dst[i] = src[i];
        dst[i + 1] = src[i + 1];
    }

    for (i = 0; i < 1024; i += 2) {
        msk[i] = (u16)(src[i] & 0x7FFF);
        msk[i + 1] = (u16)(src[i + 1] & 0x7FFF);
    }

    *(u32 *)(0x060908A8 + 8) = 0;
    *(u32 *)(0x060908A8 + 12) = 1;
    *(u16 *)(0x060908A8 + 6) = 0;
    *(u16 *)(0x060908A8 + 4) = 0;
    *(u16 *)(0x060908A8 + 0) = 0;
    *(u16 *)(0x060908A8 + 2) = 0;
}
