/* ROM 0x06055B7C */
// @func 0x06055B7C DECOMPILED
#include "sh2.h"

/* Shifts the dividend left by the count in the lower byte of the control word,
   then performs 31 iterations of shift-and-subtract division.
   Returns the remainder (when the final subtraction did not go negative)
   or the accumulated quotient (when it did). */
u32 FUN_06055b7c(u32 dividend, u32 control)
{
    u32 quotient;
    u32 divisor;
    u32 shift_count;
    u32 i;

    /* If T bit is set (dividend == 0), jump to the zero-handling path */
    if (dividend == 0) {
        /* Store 0x44E (BIOS constant) at HIGH_WORK_RAM */
        *(u32 *)0x060A7164 = 0x0000044E;
        return 0;
    }

    shift_count = control & 0xFF;
    divisor = (control >> 8) & 0xFFFF;

    /* Shift dividend left by shift_count bits */
    quotient = dividend << shift_count;

    /* 31 iterations of shift-and-subtract division */
    for (i = 0; i < 31; i++) {
        quotient <<= 1;
        if (quotient >= divisor) {
            quotient -= divisor;
        }
    }

    /* Final (32nd) iteration */
    quotient <<= 1;
    if (quotient >= divisor) {
        quotient -= divisor;
        /* Subtraction went negative: return accumulated quotient */
        return quotient;
    }

    /* No borrow: return remainder */
    return quotient + divisor;
}
