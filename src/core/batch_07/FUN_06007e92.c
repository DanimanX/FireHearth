/* ROM 0x06007E92 */
// @func 0x06007E92 DECOMPILED
#include "sh2.h"

/* Reorders its arguments and tail-calls FUN_06007f10:
 *   FUN_06007f10(a2, a0, a1)
 * The prologue stores the first two arguments as signed halfwords in the frame
 * and reloads them with `mov.w` (sign-extending, no `extu.w` follows), so they
 * are 16-bit signed parameters; the third stays a 32-bit word and becomes
 * the callee's first argument. */
extern void FUN_06007f10(u32 a0, s32 a1, s32 a2);

void FUN_06007e92(s16 a0, s16 a1, u32 a2)
{
    FUN_06007f10(a2, a0, a1);
}
