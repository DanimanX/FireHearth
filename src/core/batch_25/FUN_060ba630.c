/* ROM 0x060BA630 */
// @func 0x060BA630 DECOMPILED
#include "sh2.h"

extern u32 FUN_060ba4dc(u32 a, u32 b, u32 c);

/* Attaches a 4-byte record to the object and returns the record value.
 * The 12-byte frame keeps the argument at sp+4; the first lookup writes four
 * bytes to sp+8, the second writes four bytes to sp+0 (with the argument
 * reloaded from sp+4 in the jsr delay slot).  Both calls use size 4
 * (`mov #4,r6`).  A non-null result of either call returns 0; only when the
 * second lookup also reports success is the word at sp+0 returned. */
u32 FUN_060ba630(u32 a, u32 *out)
{
    u32 frame[3];

    frame[1] = a;
    *out = FUN_060ba4dc(a, (u32)(frame + 2), 4);
    if (*out != 0)
        return 0;
    *out = FUN_060ba4dc(frame[1], (u32)frame, 4);
    if (*out != 0)
        return 0;
    return frame[0];
}
