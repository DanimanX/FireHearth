/* ROM 0x06005308 */
// @func 0x06005308 DECOMPILED
#include "sh2.h"

extern void FUN_0600539a(u32, u32);

/* Table dispatch: entry = *(u32 *)(0x060A136C + (s8)(idx * 20)), forwarded as
 * arg 1 with the original arg 1 as arg 2 (tail bra; sp restored in the delay
 * slot). The `exts.b` narrows the byte offset, so keep the arithmetic in
 * bytes instead of indexing a u32 array. */
void FUN_06005308(u32 a0, u32 idx)
{
    FUN_0600539a(*(volatile u32 *)(0x060A136C + (s8)(idx * 20)), a0);
}
