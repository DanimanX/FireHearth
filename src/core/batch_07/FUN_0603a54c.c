/* ROM 0x0603A54C */
// @func 0x0603A54C DECOMPILED
#include "sh2.h"

/* Copies 0x60 halfwords from the block pointed to by 0x060A5D68 into the
 * halfword table at 0x0608F0A8 + 0x3A0 * 2, sets the "table updated" word at
 * 0x0608F0A6 to 1 (that is the last store of FUN_06007ac8), then tail-calls
 * the thunk that forwards the same pointer. The halfword literal at
 * 0x0603A564 is 0x03A0; 96 is materialised in the `jsr` delay slot. */
extern void FUN_06007ac8(u32 dst_index, u32 count, const u16 *src);
extern void thunk_thunk_FUN_06006706(u32 p);

#define G_060A5D68 (*(volatile u32 *)0x060A5D68)

void FUN_0603a54c(void)
{
    FUN_06007ac8(0x03A0, 0x60, (const u16 *)G_060A5D68);
    thunk_thunk_FUN_06006706(G_060A5D68);
}
