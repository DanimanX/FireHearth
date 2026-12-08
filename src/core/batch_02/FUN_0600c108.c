/* ROM 0x0600C108 */
// @func 0x0600C108 DECOMPILED
#include "sh2.h"

/* Same accessor as FUN_0600c100 but one field later: p+0xAC is a pointer to
 * a struct, and the word at +0x18 is returned. */
u32 FUN_0600c108(u32 p)
{
    return *(u32 *)(*(u32 *)(p + 0xAC) + 0x18);
}
