/* ROM 0x0603A54C */
// @func 0x0603A54C MATCHING
#include "sh2.h"

extern void FUN_06007ac8(void);
extern void thunk_thunk_FUN_06006706(void);

/* Copies 0x60 halfwords from the block pointed to by 0x060A5D68 into the
 * halfword table at 0x0608F0A8 + 0x3A0 * 2, sets the "table updated" word at
 * 0x0608F0A6 to 1 (that is the last store of FUN_06007ac8), then tail-calls
 * the thunk that forwards the same pointer. The halfword literal at
 * 0x0603A564 is 0x03A0; 96 is materialised in the `jsr` delay slot. */
#define FN_06007AC8 ((void (*)(u32, u32, const u16 *))(void *)FUN_06007ac8)
#define FN_06006650 ((void (*)(u32))(void *)thunk_thunk_FUN_06006706)
#define G_060A5D68  (*(u32 *)0x060A5D68)

void FUN_0603a54c(void)
{
    FN_06007AC8(0x03A0, 0x60, (const u16 *)G_060A5D68);
    FN_06006650(G_060A5D68);
}
