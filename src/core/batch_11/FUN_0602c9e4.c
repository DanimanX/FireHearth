/* ROM 0x0602C9E4 */
// @func 0x0602c9e4 DECOMPILED
#include "sh2.h"

/* Head of a linked array of 8-byte records; each record starts with a
 * 32-bit key, a negative key terminates the list. */
#define G_060A4914 (*(volatile u32 *)0x060A4914)

/* Looks up the record whose top key byte equals a0 and returns it, or 0.
 * The scan stops at the first record with a negative key.
 *
 * Note the comparison is asymmetric in the original: the key byte is
 * sign-extended (`exts.b`) while a0 is zero-extended (`extu.b`), so keys
 * with bit 7 set never match. That is reproduced here on purpose.
 * The 24-bit shift is written as a logical shift because the original
 * emits `shlr16`/`shlr8`, not an arithmetic shift helper. */
u32 *FUN_0602c9e4(u32 a0)
{
    u32 *p = (u32 *)G_060A4914;
    u32 w;

    for (;;) {
        w = *p;
        if ((s32)w < 0) {
            return 0;
        }
        if ((s32)(s8)(w >> 24) == (s32)(u8)a0) {
            return p;
        }
        p += 2;
    }
}
