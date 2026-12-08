/* ROM 0x06006938 */
// @func 0x06006938 DECOMPILED
#include "sh2.h"

/* Releases the handle in o->+12 through FUN_060b4954 (which is NULL-safe),
 * then clears the handle word and the halfword at +16. a0 is kept in r14
 * across the call, which is why the routine has a frame pointer. */
extern void FUN_060b4954(u32 p);

void FUN_06006938(u8 *o)
{
    FUN_060b4954(*(volatile u32 *)(o + 12));
    *(volatile u32 *)(o + 12) = 0;
    *(volatile u16 *)(o + 16) = 0;
}
