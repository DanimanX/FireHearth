/* ROM 0x060144C4 */
// @func 0x060144C4 DECOMPILED
#include "sh2.h"

/* Origin of the visible 320x240 box (0x01400000 and 0x00F00000 are 320.0 and
 * 240.0 in 16.16 fixed point, pool slots 0x060145E8 / 0x060145EC). */
#define G_060A1458 (*(s32 *)0x060A1458)
#define G_060A145C (*(s32 *)0x060A145C)

/* Object with a 16.16 position at +8 (x) and +12 (y). */
typedef struct Pos {
    u8  pad[8];
    s32 x;      /* +8  */
    s32 y;      /* +12 */
} Pos;

/* Bounds check against the viewport origin at 0x060A1458: returns 1 when
 *   (x - origin.x) or (y - origin.y) is negative or exceeds the screen extent,
 * and 0 when the point is inside.  `cmp/pz` followed by `bt` gives the
 * `>= 0` test and `cmp/gt r2,rN` (i.e. rN > limit) gives the upper bound; each
 * failure path is an `rts` with `mov #1,r0` in its delay slot. */
s32 FUN_060144c4(Pos *p)
{
    s32 dx = p->x - G_060A1458;
    s32 dy;

    if (dx < 0)
        return 1;
    if (dx > 0x01400000)
        return 1;

    dy = p->y - G_060A145C;
    if (dy < 0)
        return 1;
    if (dy > 0x00F00000)
        return 1;

    return 0;
}
