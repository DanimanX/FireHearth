/* ROM 0x06055FD4 */
// @func 0x06055FD4 DECOMPILED
#include "sh2.h"

/* Scales the 64-bit "extended float" word pair by its 11-bit exponent field
 * and returns the high 32 bits of the shifted mantissa.
 *
 * Inputs (arg1 = high word `hi`, arg2 = low word `lo`):
 *   exponent = ((hi >> 20) & 0x7FF) - 0x3FF; out of [0, 83] returns 0
 *   mantissa = (hi & 0xFFFFF) | 0x100000, then shifted left by exponent - 20
 *   as the 64-bit pair (mantissa:lo); a negative count shifts the high word
 *   right, a count of 32 or more starts the high word from `lo`.
 *   The sign bit of `hi` negates the result.
 *
 * Evidence:
 *   `mov.l r1,@-r15` .. `mov.l r5,@-r15` push five scratch registers, so the
 *   arguments are read at sp+20 / sp+24, i.e. from the caller's stack.
 *   pool 0x06056050 = 0x000007FF and 0x06056054 = 0x000FFFFF split the field;
 *   `shlr16` + `shlr2` + `shlr2` is the >>20; pool 0x0605605C = 0x000003FF is
 *   the bias; pool 0x06056058 = 0x00100000 is the implicit bit.
 *   `mov #83,r4` / `cmp/gt` bounds the exponent, `add #-20,r2` then
 *   `cmp/pz` / `bf` selects the right shift (`neg r2,r2` + `dt`/`bf/s` with
 *   `shlr r0`), the `mov #32,r4` / `cmp/ge` branch selects `mov r1,r0` +
 *   `shll r0` loop, and the remaining case runs the `shll r1` / `rotcl r0`
 *   pair - a 64-bit left shift.
 *   `shll r3` (r3 = the saved high word) sets T from the sign bit and `bf`
 *   guards `neg r0,r0`.
 *   The epilogue pops the five registers and the two stack arguments
 *   (`add #8,r15` in the `rts` delay slot); the result is in r0.
 *
 * ABI note: this is one of the SHC soft-float library routines at
 * 0x06055xxx-0x06056xxx: the caller pushes its arguments and the callee pops
 * them, so no register is used for input. Plain C cannot reproduce that
 * convention (a C call passes hi/lo in r4/r5), and the signature is therefore
 * only the C-level reading of the two stack words the routine consumes. */
u32 FUN_06055fd4(u32 hi, u32 lo)
{
    s32 n;
    u32 m;

    n = (s32)((hi >> 20) & 0x7FFu) - 0x3FF;
    if (n < 0)
        return 0;
    if (n > 83)
        return 0;

    m = (hi & 0xFFFFFu) | 0x100000u;
    n -= 20;

    if (n < 0) {
        m >>= (u32)(-n);
    } else if (n < 32) {
        if (n != 0)
            m = (m << (u32)n) | (lo >> (u32)(32 - n));
    } else {
        m = lo << (u32)(n - 32);
    }

    if (hi & 0x80000000u)
        m = 0u - m;
    return m;
}
