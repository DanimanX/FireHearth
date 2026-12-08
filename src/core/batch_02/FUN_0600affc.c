/* ROM 0x0600AFFC */
// @func 0x0600AFFC DECOMPILED
#include "sh2.h"

/* Stores the same word both at p+0x2C and 4 bytes into the object that p+0xAC
 * points at. `mov.w 0x0600B09A,r0` supplies the 0xAC index from the pool tail. */
void FUN_0600affc(u32 p, u32 v)
{
    *(u32 *)(p + 0x2C) = v;
    *(u32 *)(*(u32 *)(p + 0xAC) + 4) = v;
}
