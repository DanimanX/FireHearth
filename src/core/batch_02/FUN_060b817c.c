/* ROM 0x060B817C */
// @func 0x060B817C DECOMPILED
#include "sh2.h"

/* p points at a word holding a pointer; the routine returns that pointer
 * biased by 0x34. */
u32 FUN_060b817c(u32 *p)
{
    return *p + 0x34;
}
