/* ROM 0x060B4FD4 */
// @func 0x060B4FD4 DECOMPILED
#include "sh2.h"

extern u32 FUN_060bb784(u8 *);

/* One-shot state latch.
 *   add #12,r4 / mov r4,r5 / add #28,r5  ->  r5 = obj+0x28 (the guard word),
 *   r4 = obj+0x0C (the pointer handed to FUN_060bb784, which adds 28 to it
 *   again and therefore looks at the very same +0x28 word).
 * Answer 2 from the callee sets the state word at +0x08 to 1, and the state
 * word is returned either way. */
u32 FUN_060b4fd4(u8 *obj)
{
    if (*(volatile u32 *)(obj + 0x28) == 0) {
        if (FUN_060bb784(obj + 0x0c) == 2)
            *(volatile u32 *)(obj + 0x08) = 1;
    }
    return *(volatile u32 *)(obj + 0x08);
}
