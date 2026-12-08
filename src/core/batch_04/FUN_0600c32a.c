/* ROM 0x0600C32A */
// @func 0x0600C32A DECOMPILED
#include "sh2.h"

extern void FUN_0600c338(u32 a, u32 b);

/* 0x060A481C holds the first of three object pointers: FUN_06008100 reads
 * @0x060A481C, @(4) and @(8) from that address, so it is a 3-entry array. */
#define G_060A481C (*(volatile u32 *)0x060A481C)

/* Wrapper that replaces the first word of the argument pair: r4 becomes the
 * *value* stored at 0x060A481C (`mov.l @r4,r4`, not the address) and the
 * caller's argument moves to r5. Control leaves through a tail jump to
 * FUN_0600c338 -- `bra 0x0600C338` with the `add #4,r15` that drops the spill
 * slot in its delay slot -- so there is no `rts` of its own. */
void FUN_0600c32a(u32 a0)
{
    FUN_0600c338(G_060A481C, a0);
}
