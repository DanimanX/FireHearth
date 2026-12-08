/* ROM 0x0602816A */
// @func 0x0602816A DECOMPILED
#include "sh2.h"

extern void FUN_06028120(u32, u16 *);

/* Rectangle containment test.
 *   r13 = r4 (rectangle), r4 = r5 (second argument handed to the helper),
 *   the frame holds a two-halfword point at r15+4; `mov.l r14,@-r15` right
 *   before the call passes it as r5, so FUN_06028120(arg2, point) fills it.
 *   y   = rect[1] (r5, zero-extended), h = rect[3] (r7);
 *   `mov.w @r15` after `add r4,r0` stores x + w truncated to 16 bits (r2);
 *   `add r5,r7` then `exts.w r7,r7` gives (s16)(y + h);
 *   `exts.w r5,r5` gives (s16)y for the third test.
 * The five tests, in order, with `cmp/ge` = signed Rn >= Rm:
 *   p.x <  x          -> 0     (`bf/s` on cmp/ge r4,r6)
 *   p.x >= x + w      -> 0     (`bt`   on cmp/ge r2,r6)
 *   p.y <  (s16)y     -> 0     (`bf`   on cmp/ge r5,r0)
 *   p.y >= (s16)(y+h) -> 0     (`bt`   on cmp/ge r7,r0)
 *   otherwise         -> 1     (`bra` + `mov #1,r0`)
 * r0 is set on both exits, so the result is a 32-bit int. */
u32 FUN_0602816a(u16 *rect, u32 arg2)
{
    u16 point[2];
    u16 x;
    u16 y;
    u16 right;
    u32 px;
    s32 py;

    FUN_06028120(arg2, point);

    x = rect[0];
    y = rect[1];
    right = (u16)(x + (u16)rect[2]);

    px = (u32)point[0];
    if (px < (u32)x)
        return 0;
    if (px >= (u32)right)
        return 0;

    py = (s32)(u32)point[1];
    if (py < (s32)(s16)y)
        return 0;
    if (py >= (s32)(s16)(u16)(y + (u16)rect[3]))
        return 0;

    return 1;
}
