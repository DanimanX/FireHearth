/* ROM 0x060B4FD4 */
// @func 0x060B4FD4 DECOMPILED
#include "sh2.h"

/* One-shot state latch.
 *   add #12,r4 / mov r4,r5 / add #28,r5  ->  r5 = obj+0x28 (the guard word),
 *   r4 = obj+0x0C (the pointer handed to FUN_060bb784, which adds 28 to it
 *   again and therefore looks at the very same +0x28 word).
 * Answer 2 from the callee sets the state word at +0x08 to 1, and the state
 * word is returned either way. */
u32 FUN_060b4fd4(u8 *obj)
{
    u8 *inner = obj + 0x0c;

    if (*(u32 *)(inner + 28) == 0) {
        u32 res = ((u32 (*)(u8 *))0x060bb784)(inner);
        if (res == 2)
            *(u32 *)(obj + 0x08) = 1;
    }
    return *(u32 *)(obj + 0x08);
}
