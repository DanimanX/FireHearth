/* ROM 0x060BC818 */
// @func 0x060BC818 DECOMPILED
#include "sh2.h"

#define G_060C47F8 (*(volatile u32 *)0x060C47F8)   /* current object pointer */

/* Predicate on two words of the current object. The offsets 0x338 / 0x33C are
 * `mov.w` pool words (0x0338 / 0x033C) added to the pointer. Result is 0 only
 * when +0x338 is non-zero *and* +0x33C equals the id; 1 otherwise. */
s32 FUN_060bc818(u32 id)
{
    u32 obj = G_060C47F8;

    if (*(volatile u32 *)(obj + 0x338) == 0)
        return 1;
    if (*(volatile u32 *)(G_060C47F8 + 0x33C) == id)
        return 0;
    return 1;
}
