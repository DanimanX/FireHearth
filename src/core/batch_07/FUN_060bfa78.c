/* ROM 0x060BFA78 */
// @func 0x060BFA78 DECOMPILED
#include "sh2.h"

/* Backward word fill. The end pointer is `p + n` words and the countdown is
 * signed (`cmp/pz`), so a zero count fills nothing:
 *   end = (u16 *)((u8 *)p + n * 2);  while (--n >= 0) *--end = value;
 * The decrement sits at the loop head and the store is the `bt` target, which
 * is why the entry point branches into the middle of the loop. */
void FUN_060bfa78(u16 *p, u16 value, s32 n)
{
    u16 *end = (u16 *)((u8 *)p + n * 2);

    while (--n >= 0)
        *--end = value;
}
