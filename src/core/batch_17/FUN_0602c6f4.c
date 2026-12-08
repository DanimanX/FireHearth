/* ROM 0x0602C6F4 */
// @func 0x0602C6F4 DECOMPILED
#include "sh2.h"

extern u8 FUN_060b30a0(u32, u32, u32);
extern u8 FUN_060b2ea2(u32, u32, u32, u32);

/* Two bounded retry loops (100 tries, counter in r13, bound in r14) around
 * byte-returning helpers: each loop keeps calling until the helper returns 0
 * or the budget runs out. The first passes (0, 127, 0), the second
 * (0, arg1, (s8)arg2, 7). Finally the byte of arg1 goes to 0x0609D136. */
void FUN_0602c6f4(u32 a, u32 b)
{
    s32 i;
    s8 v = (s8)b;

    for (i = 0; i < 100; i++) {
        if (FUN_060b30a0(0, 127, 0) == 0)
            break;
    }
    for (i = 0; i < 100; i++) {
        if (FUN_060b2ea2(0, a, (u32)v, 7) == 0)
            break;
    }

    *(vu8 *)0x0609D136 = (u8)a;
}
