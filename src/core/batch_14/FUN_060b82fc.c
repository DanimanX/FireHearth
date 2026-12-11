/* ROM 0x060B82FC */
// @func 0x060B82FC DECOMPILED
#include "sh2.h"

/* Flushes the queue and advances the state word at (*handle)+0x38 from 4 to 5.
 * The base (*handle) is read once, before the call, so the store at the end
 * uses the value captured on entry (add #52,r13 with r13 = *handle). */
void FUN_060b82fc(void **handle)
{
    u32 *sub = (u32 *)((u8 *)*handle + 52);

    ((void (*)(void **))0x060b82b6)(handle);
    if (sub[1] == 4)
        ((void (*)(void *))0x060bf7d8)(handle);
    sub[1] = 5;
}
