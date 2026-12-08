/* ROM 0x06009198 */
// @func 0x06009198 DECOMPILED
#include "sh2.h"

/* Head-insert p into the singly linked list whose head lives at 0x060908C0:
 * the old head is copied to p+0x20 and the head is replaced by p (the head
 * store runs in the `rts` delay slot). */
#define G_060908C0 (*(u32 *)0x060908C0)

void FUN_06009198(u32 p)
{
    *(u32 *)(p + 0x20) = G_060908C0;
    G_060908C0 = p;
}
