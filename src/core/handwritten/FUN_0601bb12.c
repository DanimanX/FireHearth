/* ROM 0x0601BB12 */
// @func 0x0601BB12 DECOMPILED
#include "sh2.h"

/* Same shape as FUN_0601bac0 but resolving through FUN_0601baf2. Converts a
 * 16.16 pair to screen pixels with the 0x8000 rounding bias. */
#define F_ROUND 0x00008000u

extern u32 FUN_0601baf2(s32 *x, s32 *y);

u32 FUN_0601bb12(u16 *out_x, u16 *out_y)
{
    s32 fx, fy;

    u32 r = FUN_0601baf2(&fx, &fy);
    *out_x = (u16)(s16)((u32)(fx + F_ROUND) >> 16);
    *out_y = (u16)(s16)((u32)(fy + F_ROUND) >> 16);
    return r;
}
