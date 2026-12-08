/* ROM 0x060BC4F2 */
// @func 0x060BC4F2 DECOMPILED
#include "sh2.h"

#define G_060C47F8 (*(volatile u32 *)0x060C47F8)   /* current object pointer */

/* Predicate: false when the object is absent or its +0x30 word is zero,
 * otherwise true when its +0x38 word equals the id. The pointer cell is read
 * again for the second field (volatile), as in `mov.l @r5,r3` twice. */
s32 FUN_060bc4f2(u32 id)
{
    u32 obj = G_060C47F8;

    if (*(volatile u32 *)(obj + 0x30) == 0)
        return 0;
    return *(volatile u32 *)(G_060C47F8 + 0x38) == id;
}
