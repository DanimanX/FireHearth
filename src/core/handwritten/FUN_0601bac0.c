/* ROM 0x0601BAC0 */
// @func 0x0601BAC0 DECOMPILED
#include "sh2.h"

/* Converts a pair of 16.16 fixed-point values to screen pixels: asks
 * FUN_0601ba90 for the current origin-relative pair, adds the 0x8000
 * rounding bias and keeps the signed high half of each.
 *
 * The ROM builds a 16-byte frame and passes &frame[0] / &frame[1] as the two
 * out-parameters; the third slot pair (+8/+12) holds the caller's own
 * arguments, which is why they are stored before the call. */
#define F_ROUND 0x00008000u

extern u32 FUN_0601ba90(s32 *x, s32 *y);

u32 FUN_0601bac0(u16 *out_x, u16 *out_y)
{
    s32 fx, fy;

    u32 r = FUN_0601ba90(&fx, &fy);
    *out_x = (u16)(s16)((u32)(fx + F_ROUND) >> 16);
    *out_y = (u16)(s16)((u32)(fy + F_ROUND) >> 16);
    return r;
}
