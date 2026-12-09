/* ROM 0x06055958 */
// @func 0x06055958 DECOMPILED
#include "sh2.h"

#define G_060A7164 (*(u32 *)0x060A7164)

/*
 * 32-bit signed division by repeated shift-and-subtract.
 * dividend is in r4, divisor is in r6.
 * If the divisor is zero, jumps to the tail stub at 0x060559F6
 * which stores 0x0000044E to the address in G_060A7164 and returns.
 */
s32 FUN_06055958(s32 dividend, s32 divisor)
{
    s32 quotient;
    s32 remainder;
    s32 i;

    if (divisor == 0) {
        G_060A7164 = 0x0000044E;
        return 0;
    }

    quotient = 0;
    remainder = dividend;

    for (i = 0; i < 32; i++) {
        remainder <<= 1;
        if (remainder >= 0) {
            remainder -= divisor;
            quotient |= 1;
        }
        quotient <<= 1;
    }

    quotient >>= 1;
    if (remainder >= 0) {
        quotient |= 1;
    }

    return quotient;
}
