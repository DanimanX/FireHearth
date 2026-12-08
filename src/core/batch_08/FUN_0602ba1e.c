/* ROM 0x0602BA1E */
// @func 0x0602BA1E DECOMPILED
#include "sh2.h"

extern void FUN_0602ba5c(s32, s32);

/* Converts two 32-bit values to signed 16-bit by adding a 0x8000 bias and
 * taking the top half, then tail-jumps (bra, with sp restored in the delay
 * slot) to FUN_0602ba5c. */
void FUN_0602ba1e(u32 a0, u32 a1)
{
    FUN_0602ba5c((s16)((a0 + 0x8000) >> 16), (s16)((a1 + 0x8000) >> 16));
}
