/* ROM 0x060067F0 */
// @func 0x060067F0 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b4814(u32);
extern s32 FUN_060b4bb6(s32, u32, u32, s32);

/* Opens a file handle on arg 1, then reads arg 2 bytes from it at offset 0
 * with an unlimited length (-1 in r7). arg 2 is spilled to the stack because
 * r5 is caller-saved and must survive FUN_060b4814. */
s32 FUN_060067f0(u32 a, u32 b)
{
    return FUN_060b4bb6(FUN_060b4814(a), 0, b, -1);
}
