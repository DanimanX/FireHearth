/* ROM 0x0605637C */
// @func 0x0605637C MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* strlen. The counter r5 is cleared, then the loop is a pre-incremented byte
 * walk: `mov.b @r4+,r3` loads and advances the pointer before the test, and the
 * counter only grows on a non-zero byte (`bf` back to `add #1,r5`), so the
 * terminating NUL is neither counted nor re-read. The result comes back in r0
 * from the `rts` delay slot. */
u32 FUN_0605637c(const u8 *s)
{
    u32 n = 0;

    while (*s++ != 0) {
        n++;
    }
    return n;
}
