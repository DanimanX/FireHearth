/* ROM 0x060B5AE2 */
// @func 0x060B5AE2 MATCHING
#include "sh2.h"

struct B5AE2Inner {
    u32 pad[19];
    u32 val;
};

struct B5AE2Outer {
    u32 pad[3];
    struct B5AE2Inner inner;
};

/* Reads field +0x4C (76) from the embedded substruct at +0x0C (12) of the
 * argument (`add #12,r4`, `mov #76,r0`, `rts`, `mov.l @(r0,r4),r0`). */
u32 FUN_060b5ae2(struct B5AE2Outer *obj)
{
    struct B5AE2Inner *inner = &obj->inner;
    return inner->val;
}
