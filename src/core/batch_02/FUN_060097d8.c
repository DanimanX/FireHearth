/* ROM 0x060097D8 */
// @func 0x060097D8 DECOMPILED
#include "sh2.h"

/* Word table at 0x060908D0 indexed by i (`shll2 r0` then `@(r0,r1)`). */
u32 FUN_060097d8(u32 i)
{
    return ((u32 *)0x060908D0)[i];
}
