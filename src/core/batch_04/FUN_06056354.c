/* ROM 0x06056354 */
// @func 0x06056354 DECOMPILED
#include "sh2.h"

extern s32 FUN_06055d2c(u32 a, u32 b);

/* String compare wrapper. The callee is the 4-bytes-at-a-time strcmp at
 * 0x06055D2C; unusually it takes its two pointers in **r0 and r1**, not in
 * r4/r5 (`mov r0,r4` / `and r3,r1` at 0x06055D30-0x06055D36, then `mov.b
 * @r0+,r3` / `mov.b @r1+,r4`), and the original build used the same convention
 * for FUN_060564ac (strcpy). This wrapper therefore copies its arguments across
 * before the call: `mov r5,r1` just before the `mov.l` of the call target, and
 * `mov r4,r0` in the `jsr` delay slot.
 *
 * Plain C cannot place arguments in r0/r1, so the forwarding is written
 * normally: the C-level meaning is exact, but a modern GCC emits a bare tail
 * call and the r0/r1 setup is lost. Reproducing it byte-for-byte is not
 * expressible without inventing inline assembly. */
s32 FUN_06056354(u32 a, u32 b)
{
    return FUN_06055d2c(a, b);
}
