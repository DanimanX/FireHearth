/* ROM 0x06008008 */
// @func 0x06008008 DECOMPILED
#include "sh2.h"

extern void FUN_06008100(void);

/* Clears two 32-bit counters and runs the 396-byte update routine twice.
 * The first two stores are `mov.l r3,@r2` / `mov.l r3,@r1` with r3 = 0, the
 * second landing in the delay slot of `bsr FUN_06008100`; then `bra
 * FUN_06008100` with `lds.l @r15+,pr` in the delay slot turns the second call
 * into a tail call. Both branches go to the same address, so this really is two
 * invocations, not a branch into one. */
#define G_060A144C (*(volatile u32 *)0x060A144C)
#define G_060A1448 (*(volatile u32 *)0x060A1448)

void FUN_06008008(void)
{
    G_060A144C = 0;
    G_060A1448 = 0;
    FUN_06008100();
    FUN_06008100();
}
