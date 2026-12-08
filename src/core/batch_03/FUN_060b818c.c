/* ROM 0x060B818C */
// @func 0x060B818C DECOMPILED
#include "sh2.h"

/* p is a handle: the object it points at is fetched, then the word at
 * offset 0x38 (0x34 from the fetched pointer, +4 in the indexed store) is
 * set to 2. */
void FUN_060b818c(u32 *p)
{
    *(volatile u32 *)(*p + 0x38) = 2;
}
