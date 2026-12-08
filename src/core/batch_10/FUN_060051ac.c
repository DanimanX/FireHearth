/* ROM 0x060051AC */
// @func 0x060051AC DECOMPILED
#include "sh2.h"

extern void FUN_060052ac(s32);
extern void FUN_060051cc(s32);

/* Resets the five 20-byte player/entity slots: tear each one down, then let
 * its init routine rebuild it. The loop counter lives in r14 (0..4) and the
 * bound 5 in r13, so this is a plain counted loop, not five inlined calls. */
void FUN_060051ac(void)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        FUN_060052ac(i);
        FUN_060051cc(i);
    }
}
