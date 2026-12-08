/* ROM 0x06019DD8 */
// @func 0x06019DD8 DECOMPILED
#include "sh2.h"

/* Advances one animation/position step of the object: picks a per-state
 * increment, converts the object's two 32-bit position words and folds the
 * deltas produced by FUN_0600d01c back into obj+52 and obj+56.
 *
 * Evidence:
 *   `mov.b @(12,r14),r0` dispatches on the mode byte:
 *     inline pool word 0x06019E4E = 0x1999 for mode 3,
 *     inline pool word 0x06019E50 = 0x0666 for mode 16,
 *     inline pool word 0x06019E52 = 0x2666 for any other mode,
 *     r4 = 0 (`mov #0,r4`) for modes 4, 5, 6 and 8.
 *   The frame is 8 bytes (`add #-8,r15`); both words are primed with the
 *   increment (`mov.l r4,@(4,r15)` and `mov.l r4,@r15`).
 *   pool 0x06019E64 = 0x0600D14E -> FUN_0600d14e(obj+40, obj+44): the callee
 *   (48 bytes) reads only r4 and r5 and computes its flag word in r6, so it
 *   takes two arguments; `mov.l @(40,r14),r4` in the jsr delay slot and
 *   `mov.l @(44,r14),r5` supply them, and r6/r7 still hold the caller's dead
 *   values.  The original also pushes 1 twice (0x06019E18/0x06019E1A) and
 *   pops with `add #8,r15` after the call - an over-long argument list whose
 *   tail the callee never reads.  Its r0 result is moved to r6
 *   (`mov r0,r6`) for the next call.
 *   pool 0x06019E68 = 0x0600D01C -> FUN_0600d01c(&frame[4], &frame[0], r0, 1):
 *   `mov r15,r4; add #12,r4` and `mov r15,r5; add #8,r5` are evaluated with sp
 *   still at the pushed slot (the pop `mov.l @r15+,r7` is in the jsr delay
 *   slot), giving frame+4 and frame+0, and r7 = 1 comes from that pop.
 *   After the call `mov.l @(8,r15),r3` (sp is now frame+4 words up) reads
 *   frame[4] and adds it to obj+52, and `mov.l @(4,r15),r3` reads frame[0]
 *   and adds it to obj+56. */
extern s32 FUN_0600d14e(u32 a, u32 b);
extern void FUN_0600d01c(u32 *pa, u32 *pb, u32 value, u32 flag);

void FUN_06019dd8(u8 *obj)
{
    u32 d[2];       /* d[0] = frame+0, d[1] = frame+4 */
    u32 step;
    u32 ret;

    switch (*(u8 *)(obj + 12)) {
    case 3:
        step = 0x1999;
        break;
    case 4:
    case 5:
    case 6:
    case 8:
        step = 0;
        break;
    case 16:
        step = 0x0666;
        break;
    default:
        step = 0x2666;
        break;
    }

    d[0] = step;
    d[1] = step;

    ret = (u32)FUN_0600d14e(*(u32 *)(obj + 40), *(u32 *)(obj + 44));
    FUN_0600d01c(&d[1], &d[0], ret, 1);

    *(u32 *)(obj + 52) += d[1];
    *(u32 *)(obj + 56) += d[0];
}
