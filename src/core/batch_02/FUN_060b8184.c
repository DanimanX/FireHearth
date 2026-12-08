/* ROM 0x060B8184 */
// @func 0x060B8184 DECOMPILED
#include "sh2.h"

/* p holds a pointer, and the word at that pointer + 0x140 is returned; the
 * offset comes from a pool word (0x140). */
u32 FUN_060b8184(u32 *p)
{
    return *(u32 *)(*p + 0x140);
}
