/* ROM 0x06006810 */
// @func 0x06006810 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b4814(u32);
extern s32 FUN_060b4bb6(s32, u32, u32, s32);

/* Byte-for-byte the same routine as FUN_060067f0 (only the literal-pool slots
 * differ): open a handle on arg 1, then read with arg 2 / offset 0 / len -1. */
s32 FUN_06006810(u32 a, u32 b)
{
    return FUN_060b4bb6(FUN_060b4814(a), 0, b, -1);
}
