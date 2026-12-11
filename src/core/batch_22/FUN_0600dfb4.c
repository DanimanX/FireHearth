/* ROM 0x0600DFB4 */
// @func 0x0600DFB4 DECOMPILED
#include "sh2.h"

/* Clamps the 16.16 fixed-point position pair (obj[7], obj[8]) - i.e. the words
 * at obj+28 and obj+32 - into the rectangle passed in r5, rounding each
 * current value to its high word.  Returns 1 when a clamp was written, 0 when
 * the position was already inside.
 *
 * Evidence:
 *   `mov.w @r5,r6` / `mov.w @(2,r5),r0` / `add #4,r5` / `mov.w @r5,r7` /
 *   `mov.w @(2,r5),r0` read four sign-extended 16-bit limits: r6=rect[0],
 *   r14=rect[1], r7=rect[2], r0=rect[3] (r13 gets rect[3] in the bt/s delay
 *   slot).  The r5 += 4 between the pairs is why rect[0]/rect[2] bound obj+28
 *   and rect[1]/rect[3] bound obj+32.
 *   pool 0x0600E038 = 0x00008000 is added before `shlr16` (`add r3,r5` /
 *   `shlr16 r5` / `exts.w r5,r5`), i.e. round-to-nearest to the high word.
 *   Comparisons: `cmp/ge r2,r5` + `bt/s` skips the lower clamp, `cmp/gt r3,r5`
 *   + `bf` skips the upper clamp; each clamp path stores `exts.w` + `shll16`
 *   of the limit with `mov.l` to +28 / +32 and returns 1 in the branch delay
 *   slot.  Falling through both pairs reaches `mov #0,r0`. */
typedef struct {
    u32 pad[7];
    u32 x;
    u32 y;
} ObjPos;

u32 FUN_0600dfb4(ObjPos *obj, const s16 *rect)
{
    register s16 y_min, y_max;
    register s16 x_min, x_max;
    register s16 cur;

    x_min = rect[0];
    y_min = rect[1];
    rect += 2;
    x_max = rect[0];
    y_max = rect[1];

    cur = (s16)((obj->x + 0x8000u) >> 16);
    if (cur < x_min) {
        obj->x = (u32)((s32)x_min << 16);
        return 1;
    } else if (cur > x_max) {
        obj->x = (u32)((s32)x_max << 16);
        return 1;
    }

    cur = (s16)((obj->y + 0x8000u) >> 16);
    if (cur < y_min) {
        obj->y = (u32)((s32)y_min << 16);
        return 1;
    } else if (cur > y_max) {
        obj->y = (u32)((s32)y_max << 16);
        return 1;
    }
    return 0;
}
