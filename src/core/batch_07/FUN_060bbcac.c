/* ROM 0x060BBCAC */
// @func 0x060BBCAC DECOMPILED
#include "sh2.h"

/* Acquires the resource numbered o[1] (validated and pushed by FUN_060bc3e0)
 * and then releases o[3] through FUN_060bc384 as a tail call (its
 * `lds.l @r15+,pr` sits in the `jmp` delay slot). Both helpers return a
 * status in r0 (negative error codes) that this caller discards.
 * The object pointer is spilled to the stack at entry only because o[3] is
 * needed after the first call. */
extern s32 FUN_060bc3e0(u32 id);
extern s32 FUN_060bc384(u32 id);

void FUN_060bbcac(u32 *o)
{
    FUN_060bc3e0(o[1]);
    FUN_060bc384(o[3]);
}
