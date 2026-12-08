/* ROM 0x0602C97C */
// @func 0x0602C97C DECOMPILED
#include "sh2.h"

/* Copies one 96-byte entry (12 pairs of words, second word masked to 24
 * bits) out of the table at 0x06069EA0 into the buffer whose address is the
 * word at 0x060A4910, terminates with 0xFFFFFFFF, then waits for a transfer
 * to finish and publishes the index:
 *
 *   idx = (u8)arg;                          (`mov.b r4,@r15` / `extu.b`)
 *   dst = *(u32 *)0x060A4910;
 *   src = 0x06069EA0 + idx * 96;            (`shll`, `add`, `shll2`, `shll`,
 *                                            `shll2` = *96)
 *   n = 12;                                 (`mov #12,r5` in the `bra`
 *                                            delay slot; the test is at the
 *                                            bottom of the copy loop)
 *   while (n != 0) {
 *       n--;                                (`add #-1,r5`)
 *       *dst++ = *src++;                    (`mov.l @r6+,r2` / `mov.l r2,@r4`)
 *       *dst++ = *src++ & 0x00FFFFFF;       (`and` with pool word 0x00FFFFFF)
 *   }
 *   *dst = 0xFFFFFFFF;                      (`mov #-1,r3`)
 *   for (i = 0; i < 100; i++)               (`mov #100,r14`; `cmp/ge` at the
 *       if (FUN_060b2a7c(0) == 0) break;     top, counter increment in the
 *                                            `bt/s` delay slot, call result
 *                                            `extu.b`, `bf` loops while != 0)
 *   *(u16 *)0x0609D134 = idx;               (`mov.w` store of the saved byte)
 *
 * The loop stops on the first zero result (not on a non-zero one) because the
 * fall-through path is the exit. Nothing is returned. */
extern u32 FUN_060b2a7c(u32 x);

void FUN_0602c97c(u32 arg)
{
    volatile u32 *dst = (volatile u32 *)*(volatile u32 *)0x060A4910;
    u32 *src = (u32 *)(0x06069EA0 + (u32)(u8)arg * 96);
    s32 n = 12;
    s32 i;

    while (n != 0) {
        n--;
        *dst++ = *src++;
        *dst++ = *src++ & 0x00FFFFFFu;
    }
    *dst = 0xFFFFFFFFu;

    for (i = 0; i < 100; i++) {
        if ((u8)FUN_060b2a7c(0) == 0)
            break;
    }

    *(volatile u16 *)0x0609D134 = (u16)(u8)arg;
}
