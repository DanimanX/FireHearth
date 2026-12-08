/* ROM 0x060B1BBC */
// @func 0x060B1BBC MATCHING
#include "sh2.h"

/* `mov r4,r0` then `shll16 r0` in the delay slot of `rts`: the low half of the
 * argument is moved into the high half and the low half is zeroed. No memory
 * or arithmetic flags involved. */
u32 FUN_060b1bbc(u32 value)
{
    return value << 16;
}
