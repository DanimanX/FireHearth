/* ROM 0x0600C100 */
// @func 0x0600C100 DECOMPILED
#include "sh2.h"

/* `mov.w 0x0600C11E,r0` loads the constant 0xAC from the pool tail, so the
 * object at p+0xAC is a pointer to a struct whose word at +0x14 is returned. */
u32 FUN_0600c100(u32 p)
{
    return *(u32 *)(*(u32 *)(p + 0xAC) + 0x14);
}
