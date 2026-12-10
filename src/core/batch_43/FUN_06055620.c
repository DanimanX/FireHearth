/* ROM 0x06055620 */
// @func 0x06055620 DECOMPILED
#include "sh2.h"

/*
 * IEEE 754 double-precision floating-point addition helper (_addd).
 * Operates on big-endian 32-bit word pairs (hi, lo) without 64-bit types.
 */
void FUN_06055620(u32 *out, u32 a_hi, u32 a_lo, u32 b_hi, u32 b_lo)
{
    u32 tmp;
    u32 sign_a;
    u32 sign_b;
    s32 exp_a;
    s32 exp_b;
    u32 man_a_hi;
    u32 man_a_lo;
    u32 man_b_hi;
    u32 man_b_lo;
    s32 diff;
    u32 sticky;
    u32 carry;

    /* Order operands by magnitude (ignoring sign bit) */
    if ((a_hi << 1) < (b_hi << 1)) {
        tmp = a_hi; a_hi = b_hi; b_hi = tmp;
        tmp = a_lo; a_lo = b_lo; b_lo = tmp;
    }

    sign_a = a_hi & 0x80000000U;
    sign_b = b_hi & 0x80000000U;
    exp_a = (s32)((a_hi >> 20) & 0x7FFU);
    exp_b = (s32)((b_hi >> 20) & 0x7FFU);
    man_a_hi = a_hi & 0x000FFFFFU;
    man_a_lo = a_lo;
    man_b_hi = b_hi & 0x000FFFFFU;
    man_b_lo = b_lo;

    /* Handle NaN and Infinity */
    if (exp_a == 0x7FF) {
        if (man_a_hi != 0 || man_a_lo != 0) {
            out[0] = 0x7FF00000U;
            out[1] = 0x00000001U;
            return;
        }
        if (exp_b == 0x7FF) {
            if (man_b_lo != 0 || sign_a != sign_b) {
                out[0] = 0x7FF00000U;
                out[1] = 0x00000001U;
                return;
            }
        }
        out[0] = sign_a | 0x7FF00000U;
        out[1] = 0;
        return;
    }

    /* Handle zero and subnormal operands */
    if (exp_b == 0) {
        if (exp_a == 0) {
            if (man_a_hi == 0 && man_a_lo == 0) {
                if (man_b_lo == 0) {
                    out[0] = sign_a & sign_b;
                    out[1] = 0;
                    return;
                }
                out[0] = sign_b | man_b_hi;
                out[1] = man_b_lo;
                return;
            }
            if (man_b_hi == 0 && man_b_lo == 0) {
                out[0] = sign_a | man_a_hi;
                out[1] = man_a_lo;
                return;
            }
            /* Normalize subnormal a */
            man_a_hi = (man_a_hi << 1) | (man_a_lo >> 31);
            man_a_lo <<= 1;
            while (man_a_hi < 0x00100000U) {
                man_a_hi = (man_a_hi << 1) | (man_a_lo >> 31);
                man_a_lo <<= 1;
                exp_a--;
            }
        } else {
            if (man_b_hi == 0 && man_b_lo == 0) {
                out[0] = sign_a | ((u32)exp_a << 20) | man_a_hi;
                out[1] = man_a_lo;
                return;
            }
        }

        /* Normalize subnormal b */
        man_b_hi = (man_b_hi << 1) | (man_b_lo >> 31);
        man_b_lo <<= 1;
        while (man_b_hi < 0x00100000U) {
            man_b_hi = (man_b_hi << 1) | (man_b_lo >> 31);
            man_b_lo <<= 1;
            exp_b--;
        }

        if (exp_b > exp_a) {
            tmp = sign_a; sign_a = sign_b; sign_b = tmp;
            diff = exp_a; exp_a = exp_b; exp_b = diff;
            tmp = man_a_hi; man_a_hi = man_b_hi; man_b_hi = tmp;
            tmp = man_a_lo; man_a_lo = man_b_lo; man_b_lo = tmp;
        }
    }

    /* Shift mantissas left by 3 for guard/round/sticky bits and set implicit 1 */
    man_a_hi = (man_a_hi << 3) | (man_a_lo >> 29) | 0x00800000U;
    man_a_lo <<= 3;
    man_b_hi = (man_b_hi << 3) | (man_b_lo >> 29) | 0x00800000U;
    man_b_lo <<= 3;

    /* Align b mantissa to exp_a */
    diff = exp_a - exp_b;
    if (diff > 54) {
        man_b_hi = 0;
        man_b_lo = 1;
    } else if (diff > 0) {
        sticky = 0;
        if (diff >= 32) {
            if (man_b_lo != 0) {
                sticky = 1;
            }
            man_b_lo = man_b_hi;
            man_b_hi = 0;
            diff -= 32;
        }
        if (diff > 0) {
            if ((man_b_lo & ((1U << diff) - 1U)) != 0) {
                sticky = 1;
            }
            man_b_lo = (man_b_lo >> diff) | (man_b_hi << (32 - diff));
            man_b_hi >>= diff;
        }
        man_b_lo |= sticky;
    }

    /* Add or subtract aligned mantissas */
    if (sign_a == sign_b) {
        man_a_lo += man_b_lo;
        carry = (man_a_lo < man_b_lo) ? 1U : 0U;
        man_a_hi += man_b_hi + carry;

        if (man_a_hi >= 0x01000000U) {
            sticky = man_a_lo & 1U;
            man_a_lo = (man_a_lo >> 1) | (man_a_hi << 31) | sticky;
            man_a_hi >>= 1;
            exp_a++;
            if (exp_a >= 0x7FF) {
                out[0] = sign_a | 0x7FF00000U;
                out[1] = 0;
                return;
            }
        }
    } else {
        if (man_a_hi == man_b_hi && man_a_lo == man_b_lo) {
            out[0] = 0;
            out[1] = 0;
            return;
        }

        if (man_a_hi < man_b_hi || (man_a_hi == man_b_hi && man_a_lo < man_b_lo)) {
            carry = (man_b_lo < man_a_lo) ? 1U : 0U;
            man_a_lo = man_b_lo - man_a_lo;
            man_a_hi = man_b_hi - man_a_hi - carry;
            sign_a = sign_b;
        } else {
            carry = (man_a_lo < man_b_lo) ? 1U : 0U;
            man_a_lo -= man_b_lo;
            man_a_hi -= man_b_hi + carry;
        }

        /* Normalize result */
        if (man_a_hi == 0) {
            man_a_hi = man_a_lo;
            man_a_lo = 0;
            exp_a -= 32;
        }
        if ((man_a_hi & 0xFFFF0000U) == 0) {
            man_a_hi = (man_a_hi << 16) | (man_a_lo >> 16);
            man_a_lo <<= 16;
            exp_a -= 16;
        }
        while (man_a_hi >= 0x01000000U) {
            man_a_lo = (man_a_lo >> 1) | (man_a_hi << 31);
            man_a_hi >>= 1;
            exp_a++;
        }
        while (man_a_hi < 0x00800000U) {
            man_a_hi = (man_a_hi << 1) | (man_a_lo >> 31);
            man_a_lo <<= 1;
            exp_a--;
        }
    }

    /* Denormalize if exponent underflowed */
    if (exp_a <= 0) {
        diff = 1 - exp_a;
        exp_a = 0;
        while (diff > 0) {
            man_a_lo = (man_a_lo >> 1) | (man_a_hi << 31);
            man_a_hi >>= 1;
            diff--;
        }
    }

    /* Round to nearest even */
    if ((man_a_lo & 4U) != 0 && (man_a_lo & 11U) != 0) {
        man_a_lo += 8U;
        if (man_a_lo < 8U) {
            man_a_hi++;
        }
        if (man_a_hi >= 0x01000000U) {
            man_a_lo = (man_a_lo >> 1) | (man_a_hi << 31);
            man_a_hi >>= 1;
            exp_a++;
        }
    }

    /* Pack IEEE 754 double */
    man_a_lo = (man_a_lo >> 3) | (man_a_hi << 29);
    man_a_hi = (man_a_hi >> 3) & 0x000FFFFFU;
    out[0] = sign_a | (((u32)exp_a & 0x7FFU) << 20) | man_a_hi;
    out[1] = man_a_lo;
}
