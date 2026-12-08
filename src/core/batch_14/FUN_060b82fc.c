/* ROM 0x060B82FC */
// @func 0x060B82FC DECOMPILED
#include "sh2.h"

extern void FUN_060b82b6(void **);
extern void FUN_060bf7d8(void *);

/* Flushes the queue and advances the state word at (*handle)+0x38 from 4 to 5.
 * The base (*handle) is read once, before the call, so the store at the end
 * uses the value captured on entry (add #52,r13 with r13 = *handle). */
void FUN_060b82fc(void **handle)
{
    u8 *obj = (u8 *)*handle;

    FUN_060b82b6(handle);
    if (*(volatile u32 *)(obj + 0x38) == 4)
        FUN_060bf7d8(handle);
    *(volatile u32 *)(obj + 0x38) = 5;
}
