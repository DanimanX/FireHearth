/* ROM 0x060BC0DA */
// @func 0x060BC0DA DECOMPILED
#include "sh2.h"

extern void FUN_060bc4f2(u32);

/* Forwards the word at +0x1C of the object as the only argument of a tail
 * call to FUN_060bc4f2. */
void FUN_060bc0da(u32 p)
{
    FUN_060bc4f2(*(volatile u32 *)(p + 0x1C));
}
