/* ROM 0x060BC818 */
// @func 0x060BC818 DECOMPILED
#include "sh2.h"

typedef struct {
    u8 pad[0x338];
    u32 f338;
    u32 f33c;
} Obj_060bc818;

#define G_060C47F8 (*(Obj_060bc818 * volatile *)0x060C47F8)

/* Predicate on two words of the current object. The offsets 0x338 / 0x33C are
 * `mov.w` pool words (0x0338 / 0x033C) added to the pointer. Result is 0 only
 * when +0x338 is non-zero *and* +0x33C equals the id; 1 otherwise. */
s32 FUN_060bc818(u32 id)
{
    if (G_060C47F8->f338 != 0 && G_060C47F8->f33c == id)
        return 0;
    return 1;
}
