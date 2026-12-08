/* ROM 0x06056438 */
// @func 0x06056438 DECOMPILED
#include "sh2.h"

/* 4-bytes-at-a-time string compare in the SDK's hand-written convention: the
 * two pointers arrive in **r0 and r1**, not in r4/r5 (the same convention as
 * FUN_06055d2c / FUN_060564ac, see src/core/batch_04/FUN_06056354.c), and
 * `mov.l r5,@-r15` only saves the scratch r5 it uses for the zero byte.
 *
 * Word loop (four comparisons unrolled, head at 0x06056440):
 *   cmp/str r5,r4 with r5 = 0 tests whether any byte of the word from the
 *   second string is zero; if so the tail at 0x06056472 rewinds both
 *   pointers by 4 and compares byte by byte (`cmp/eq r5,r4` terminates on a
 *   zero byte, `cmp/eq r3,r4` on a mismatch).  Otherwise a word mismatch
 *   returns the *word* difference: r0 = r3, `sub r4,r0`.
 *
 * The shared return at 0x0605649E always yields r3 - r4 (the last byte or
 * word loaded from either string).  C cannot place arguments in r0/r1, so
 * the pointers are ordinary parameters here; the epilogue also pops two
 * further 4-byte stack arguments into r4/r3 that the body never uses (a
 * stack adjustment plain C cannot express). */
s32 FUN_06056438(const u8 *a, const u8 *b)
{
    const u8 *pa = a;
    const u8 *pb = b;
    u32 wa;
    u32 wb;

    for (;;) {
        wa = *(const u32 *)pa;
        wb = *(const u32 *)pb;
        /* `cmp/str r5,r4` with r5 == 0: is any byte of wb zero? */
        if (((wb - 0x01010101u) & ~wb & 0x80808080u) != 0)
            break;
        if (wa != wb)
            return (s32)(wa - wb);
        pa += 4;
        pb += 4;
    }

    for (;;) {
        u8 ca = *pa++;
        u8 cb = *pb++;

        if (cb == 0 || ca != cb)
            return (s32)ca - (s32)cb;
    }
}
