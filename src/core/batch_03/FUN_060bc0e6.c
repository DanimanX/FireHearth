/* ROM 0x060BC0E6 */
// @func 0x060BC0E6 DECOMPILED
#include "sh2.h"

extern void FUN_060bc4cc(u32);

/* Forwards the word at +0x1C of the object as the only argument of a tail
 * call to FUN_060bc4cc. */
void FUN_060bc0e6(u32 p)
{
    FUN_060bc4cc(*(volatile u32 *)(p + 0x1C));
}
