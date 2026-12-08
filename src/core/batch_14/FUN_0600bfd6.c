/* ROM 0x0600BFD6 */
// @func 0x0600BFD6 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b1c0c(s32);
extern s32 FUN_060b1b94(s32, s32);

/* *p1 = a3 and *p2 = a4 - FUN_060b1b94(a5, FUN_060b1c0c(0x002D0000)).
 * The frame only exists to keep a3 (r6) and a5 (r7) alive across the first
 * call: r6 is stored straight through *p1, both are also spilled, and a5 is
 * recovered with `mov.l @(16,r15)` - 16 bytes past the current frame, i.e. the
 * caller's outgoing slot, so a5 is the 5th argument and arrives on the stack.
 * 0x002D0000 is a constant address handed to FUN_060b1c0c. */
void FUN_0600bfd6(u32 *p1, s32 *p2, u32 a3, s32 a4, u32 a5)
{
    s32 scale;

    *p1 = a3;
    scale = FUN_060b1c0c(0x002d0000);
    *p2 = a4 - FUN_060b1b94(a5, scale);
}
