/* ROM 0x0602DE0C */
// @func 0x0602DE0C DECOMPILED
#include "sh2.h"

/* Bounds-checked table dispatch.  A negative index returns immediately; an
 * index above FUN_0602de08()-1 (cmp/gt against the freshly computed count-1)
 * also returns.  Otherwise the two housekeeping hooks run
 * (FUN_06004f08, FUN_060aeb48) and the word from the table at 0x0606C2A0
 * indexed by `index` is tail-called through FUN_0602e14c (`bra`, with the
 * r14 restore in the delay slot). */
extern s32 FUN_0602de08(void);
extern void FUN_06004f08(void);
extern void FUN_060aeb48(void);
extern void FUN_0602e14c(u32 entry);

#define G_0606C2A0 ((const volatile u32 *)0x0606C2A0)

void FUN_0602de0c(s32 index)
{
    if (index < 0)
        return;
    if (index > FUN_0602de08() - 1)
        return;

    FUN_06004f08();
    FUN_060aeb48();
    FUN_0602e14c(G_0606C2A0[index]);
}
