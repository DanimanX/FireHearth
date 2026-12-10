/* ROM 0x0601DA8E */
// @func 0x0601DA8E DECOMPILED
#include "sh2.h"

/* Tests whether the current player position (rounded from 16.16 fixed-point
 * fields +28/+32 of *(u32 *)0x060A481C) lies inside the trigger rectangle
 * [x1..x2, y1..y2] at offsets +10..+16 of obj. Updates obj[19] and returns
 * -1 for an invalid box, 1 on active/rising-edge trigger, or 0 otherwise. */
s32 FUN_0601da8e(u32 obj)
{
    u32 player;
    s16 px;
    s16 py;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;

    player = *(u32 *)0x060A481C;
    px = (s16)((*(u32 *)(player + 28) + 0x00008000) >> 16);
    py = (s16)((*(u32 *)(player + 32) + 0x00008000) >> 16);

    x1 = *(s16 *)(obj + 10);
    y1 = *(s16 *)(obj + 12);
    x2 = *(s16 *)(obj + 14);
    y2 = *(s16 *)(obj + 16);

    if (x1 < 0 || y1 < 0 || x2 < 0 || y2 < 0) {
        return -1;
    }

    if (px < x1 || py < y1 || x2 < px || y2 < py) {
        *(s8 *)(obj + 19) = 0;
        return 0;
    }

    if (*(s8 *)(obj + 18) != -1) {
        *(s8 *)(obj + 19) = 1;
        return 1;
    }

    if (*(s8 *)(obj + 19) == 0) {
        *(s8 *)(obj + 19) = 1;
        return 1;
    }

    return 0;
}
