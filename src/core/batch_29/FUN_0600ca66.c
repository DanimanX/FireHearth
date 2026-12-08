/* ROM 0x0600CA66 */
// @func 0x0600CA66 DECOMPILED
#include "sh2.h"

/* Steps a probe position over an object until FUN_0600c4d8 reports success.
 *
 * Evidence:
 *   r4 (base), r5 (start) and r6 (step) are the only live inputs; they are
 *   parked in r9/r10/r11, with r11 keeping the full 32-bit step and r4 taking
 *   only `exts.w r11,r4` (the low half of the step, sign-extended).
 *   `cmp/pz r4` picks r13 = r4 when non-negative and r13 = -r4 otherwise
 *   (`neg r4,r13` in the bra delay slot), then the rts-delay-style
 *   `neg r13,r12` sets r12 = -r13.
 *   Loop head 0x0600CAA8: r6 = 1, r5 = r14, `bsr 0x0600C4D8` with r4 = r9 in
 *   the delay slot.  The returned byte is sign-extended (`exts.b r0,r0`) and
 *   tested.
 *   Non-zero result walks to 0x0600CA98: `sub r13,r12` moves the running
 *   offset by one step; `extu.w` on both sides feeds a `cmp/ge`, i.e. the
 *   comparison is on the zero-extended 16-bit values.  If it holds, r14 is
 *   advanced by the *full* r11 (`add r11,r14`) and the loop restarts,
 *   otherwise the original start value (r10) is returned.
 *   A zero result returns the current position (r14).
 *   The 12 bytes at 0x0600CA8C..0x0600CA96 are dead data between the two
 *   halves of the routine - nothing branches into them. */
extern s32 FUN_0600c4d8(u32 obj, u32 pos, u32 flags);

u32 FUN_0600ca66(u32 obj, u32 start, u32 step)
{
    s32 half = (s16)step;           /* exts.w r11,r4 */
    s32 d = half < 0 ? -half : half;
    s32 alt = -d;                   /* neg r13,r12 */
    s32 pos = (s32)start;

    for (;;) {
        if ((s8)FUN_0600c4d8(obj, (u32)pos, 1) != 0) {
            alt -= d;
            if ((u32)(u16)alt >= (u32)(u16)d)
                pos += (s32)step;   /* add r11,r14 */
            else
                return start;
        } else {
            return (u32)pos;
        }
    }
}
