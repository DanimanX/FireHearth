/* ROM 0x060BC4CC */
// @func 0x060BC4CC DECOMPILED
#include "sh2.h"

/* Releases the handle `h` held in the object stored at 0x060C47F8:
 *   -7 (0xFFFFFFF9) when the object is idle (+0x30 == 0),
 *   -9 (0xFFFFFFF7) when +0x38 does not match h,
 *    0 after clearing +0x30.
 * The pointer at 0x060C47F8 is reloaded for every access. */
#define G_060C47F8 (*(volatile u32 *)0x060C47F8)

s32 FUN_060bc4cc(u32 h)
{
    if (*(volatile u32 *)(G_060C47F8 + 0x30) == 0)
        return -7;
    if (*(volatile u32 *)(G_060C47F8 + 0x38) != h)
        return -9;
    *(volatile u32 *)(G_060C47F8 + 0x30) = 0;
    return 0;
}
