/* ROM 0x060B818C */
// @func 0x060B818C MATCHING
#include "sh2.h"

/* p is a handle: the object pointer is dereferenced, biased to the embedded
 * substruct at +0x34 (13 words), and its word at +4 (overall +0x38) is set
 * to 2. */
void FUN_060b818c(u32 **p)
{
    u32 *sub = *p + 13;
    sub[1] = 2;
}
