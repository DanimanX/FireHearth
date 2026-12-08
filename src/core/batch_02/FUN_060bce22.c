/* ROM 0x060BCE22 */
// @func 0x060BCE22 DECOMPILED
#include "sh2.h"

/* 0x060C47F8 holds a pointer to the current object (or NULL); the argument is
 * stored 0x3C bytes into it, in the `rts` delay slot. */
#define G_060C47F8 (*(u32 *)0x060C47F8)

void FUN_060bce22(u32 v)
{
    *(u32 *)(G_060C47F8 + 0x3C) = v;
}
