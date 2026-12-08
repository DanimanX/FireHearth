/* ROM 0x0601BA90 */
// @func 0x0601BA90 DECOMPILED
#include "sh2.h"

/* Translates a 3-word vector into the local frame of the origin at
 * 0x060A1458 and forwards it with two pass-through arguments:
 *   FUN_0600bfd6(arg1, arg2,
 *                v[0] - g->x,
 *                v[1] - g->y,
 *                v[2]);                      (5th argument pushed on the stack:
 *                                             `mov.l r3,@-r15`, popped by the
 *                                             `add #12,r15` after the call)
 * r4/r5 are never written, so they are the caller's arguments and are handed
 * straight to FUN_0600bfd6; r6 is the vector pointer. Only the first two words
 * of the origin are subtracted - the Z term is passed through untouched.
 * FUN_0600bf1c (0x0600BF1C) performs the same subtraction with the high 16
 * bits masked off; the origin cells are therefore most likely 16.16 values,
 * but that is not visible in *this* routine. */
typedef struct {
    s32 x; /* +0x00 */
    s32 y; /* +0x04 */
    s32 z; /* +0x08 */
} Vec3_060A1458;

#define G_060A1458 (*(volatile Vec3_060A1458 *)0x060A1458)

extern void FUN_0600bfd6(s32 *out_x, s32 *out_y, s32 dx, s32 dy, s32 z);

void FUN_0601ba90(s32 *out_x, s32 *out_y, s32 *v)
{
    FUN_0600bfd6(out_x, out_y,
                 v[0] - G_060A1458.x,
                 v[1] - G_060A1458.y,
                 v[2]);
}
