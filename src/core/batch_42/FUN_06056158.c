/* ROM 0x06056158 */
// @func 0x06056158 DECOMPILED
#include "sh2.h"

/* Unsigned 32x32 -> 64-bit multiply without 64-bit integer types (C89). */
static void umul32(u32 a, u32 b, u32 *hi, u32 *lo)
{
    u32 a_lo;
    u32 a_hi;
    u32 b_lo;
    u32 b_hi;
    u32 p0;
    u32 p1;
    u32 p2;
    u32 p3;
    u32 mid;
    u32 carry;

    a_lo = a & 0xFFFFU;
    a_hi = a >> 16;
    b_lo = b & 0xFFFFU;
    b_hi = b >> 16;

    p0 = a_lo * b_lo;
    p1 = a_lo * b_hi;
    p2 = a_hi * b_lo;
    p3 = a_hi * b_hi;

    mid = (p0 >> 16) + (p1 & 0xFFFFU) + (p2 & 0xFFFFU);
    carry = mid >> 16;

    *lo = (p0 & 0xFFFFU) | (mid << 16);
    *hi = p3 + (p1 >> 16) + (p2 >> 16) + carry;
}

/* SHC IEEE-754 double-precision floating-point multiplication helper.
 * Multiplies big-endian double (a_hi:a_lo) by (b_hi:b_lo) and writes the
 * rounded IEEE-754 result to out[0] (high word) and out[1] (low word). */
void FUN_06056158(u32 *out, u32 a_hi, u32 a_lo, u32 b_hi, u32 b_lo)
{
    u32 sign;
    s32 exp_a;
    s32 exp_b;
    s32 exp_r;
    u32 m_a_hi;
    u32 m_a_lo;
    u32 m_b_hi;
    u32 m_b_lo;
    u32 p_ll_hi;
    u32 p_ll_lo;
    u32 p_hh_hi;
    u32 p_hh_lo;
    u32 p_hl_hi;
    u32 p_hl_lo;
    u32 p_lh_hi;
    u32 p_lh_lo;
    u32 r0;
    u32 r1;
    u32 r3;
    u32 r6;
    u32 r7;
    u32 r9;
    u32 c;
    s32 shift;

    sign = (a_hi ^ b_hi) & 0x80000000U;
    exp_a = (s32)((a_hi >> 20) & 0x7FFU);
    exp_b = (s32)((b_hi >> 20) & 0x7FFU);
    m_a_hi = a_hi & 0x000FFFFFU;
    m_a_lo = a_lo;
    m_b_hi = b_hi & 0x000FFFFFU;
    m_b_lo = b_lo;

    if (exp_a == 0x7FF) {
        if (m_a_hi != 0 || m_a_lo != 0) {
            out[0] = 0x7FF00000U;
            out[1] = 1U;
            return;
        }
        if (exp_b == 0x7FF) {
            if (m_b_hi != 0 || m_b_lo != 0) {
                out[0] = 0x7FF00000U;
                out[1] = 1U;
                return;
            }
            out[0] = sign | 0x7FF00000U;
            out[1] = 0U;
            return;
        }
        if (exp_b == 0 && m_b_hi == 0 && m_b_lo == 0) {
            out[0] = 0x7FF00000U;
            out[1] = 1U;
            return;
        }
        out[0] = sign | 0x7FF00000U;
        out[1] = 0U;
        return;
    }

    if (exp_b == 0x7FF) {
        if (m_b_hi != 0 || m_b_lo != 0) {
            out[0] = 0x7FF00000U;
            out[1] = 1U;
            return;
        }
        if (exp_a == 0 && m_a_hi == 0 && m_a_lo == 0) {
            out[0] = 0x7FF00000U;
            out[1] = 1U;
            return;
        }
        out[0] = sign | 0x7FF00000U;
        out[1] = 0U;
        return;
    }

    if (exp_a == 0) {
        if (m_a_hi == 0 && m_a_lo == 0) {
            out[0] = sign;
            out[1] = 0U;
            return;
        }
        m_a_hi = (m_a_hi << 1) | (m_a_lo >> 31);
        m_a_lo <<= 1;
        while (m_a_hi < 0x00100000U) {
            m_a_hi = (m_a_hi << 1) | (m_a_lo >> 31);
            m_a_lo <<= 1;
            exp_a--;
        }
    }

    if (exp_b == 0) {
        if (m_b_hi == 0 && m_b_lo == 0) {
            out[0] = sign;
            out[1] = 0U;
            return;
        }
        m_b_hi = (m_b_hi << 1) | (m_b_lo >> 31);
        m_b_lo <<= 1;
        while (m_b_hi < 0x00100000U) {
            m_b_hi = (m_b_hi << 1) | (m_b_lo >> 31);
            m_b_lo <<= 1;
            exp_b--;
        }
    }

    exp_r = exp_a + exp_b - 0x3FF;
    if (exp_r >= 0x7FF) {
        out[0] = sign | 0x7FF00000U;
        out[1] = 0U;
        return;
    }
    if (exp_r < -53) {
        out[0] = sign;
        out[1] = 0U;
        return;
    }

    m_a_hi |= 0x00100000U;
    m_b_hi |= 0x00100000U;

    umul32(m_a_lo, m_b_lo, &p_ll_hi, &p_ll_lo);
    umul32(m_a_hi, m_b_hi, &p_hh_hi, &p_hh_lo);
    umul32(m_a_hi, m_b_lo, &p_hl_hi, &p_hl_lo);
    umul32(m_a_lo, m_b_hi, &p_lh_hi, &p_lh_lo);

    r3 = p_ll_lo;
    r7 = p_hl_lo + p_ll_hi;
    c = (r7 < p_hl_lo) ? 1U : 0U;
    r6 = p_lh_hi + p_hl_hi + c;
    c = (r6 < p_lh_hi || (c != 0 && r6 == p_lh_hi)) ? 1U : 0U;

    r0 = p_lh_lo + r7;
    if (r0 < p_lh_lo) {
        r6++;
        if (r6 == 0) {
            c++;
        }
    }
    r1 = p_hh_lo + r6;
    if (r1 < p_hh_lo) {
        c++;
    }
    r9 = p_hh_hi + c;

    if (r3 != 0) {
        r0 |= 1U;
    }

    /* Extract 16-bit aligned middle words and shift right by 1 (total >> 17). */
    r3 = (r0 << 16) | (r3 >> 16);
    r0 = (r1 << 16) | (r0 >> 16);
    r1 = (r9 << 16) | (r1 >> 16);

    r3 = (r3 >> 1) | (r0 << 31);
    r0 = (r0 >> 1) | (r1 << 31);
    r1 >>= 1;

    if ((r1 & 0x01000000U) != 0) {
        r3 = (r3 >> 1) | (r0 << 31);
        r0 = (r0 >> 1) | (r1 << 31);
        r1 >>= 1;
        exp_r++;
        if (exp_r == 0x7FF) {
            out[0] = sign | 0x7FF00000U;
            out[1] = 0U;
            return;
        }
    }

    if (r3 != 0) {
        r0 |= 1U;
    }

    if (exp_r <= 0) {
        shift = 1 - exp_r;
        exp_r = 0;
        while (shift > 0) {
            c = r0 & 1U;
            r0 = (r0 >> 1) | (r1 << 31);
            r1 >>= 1;
            r0 |= c;
            shift--;
        }
        if ((r0 & 4U) != 0 && (r0 & 11U) != 0) {
            r0 += 8U;
            if (r0 < 8U) {
                r1++;
            }
            if (r1 >= 0x00800000U) {
                exp_r++;
            }
        }
    } else {
        if ((r0 & 4U) != 0 && (r0 & 11U) != 0) {
            r0 += 8U;
            if (r0 < 8U) {
                r1++;
            }
            if (r1 >= 0x01000000U) {
                r0 = (r0 >> 1) | (r1 << 31);
                r1 >>= 1;
                exp_r++;
            }
        }
    }

    r0 = (r0 >> 3) | (r1 << 29);
    r1 = ((r1 >> 3) & 0x000FFFFFU) | ((u32)exp_r << 20) | sign;

    out[0] = r1;
    out[1] = r0;
}
