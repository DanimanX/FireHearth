/* ROM 0x0603C60C */
// @func 0x0603C60C DECOMPILED
#include "sh2.h"

/* Signed-short compare; on mismatch raise/route event (0, 15). r6/r7 are
 * overwritten here (`mov #0,r6`), so they are not parameters. */
extern u32 FUN_0602c84c(u32 a0, u32 a1);

void FUN_0603c60c(s32 a0, s32 a1)
{
    if ((s16)a0 != (s16)a1)
        FUN_0602c84c(0, 15);
}
