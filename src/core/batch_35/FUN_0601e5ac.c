/* ROM 0x0601E5AC */
// @func 0x0601E5AC DECOMPILED
#include "sh2.h"

#define CALL_0601E61A ((void (*)(u8 *))0x0601E61A)
extern u8 *FUN_0600c108(u8 *sub);
extern void FUN_06007ac8(u16 arg0, s16 arg1, u32 addr);

/* Looks up a 16-bit entry index in table[slot].  If 0xFFFF, delegates to
 * FUN_0601e61a(obj + 20); otherwise resolves the base descriptor via
 * FUN_0600c108(obj + 20) and passes the 32-byte-strided entry address to
 * FUN_06007ac8 along with fields at obj+0xF4 and obj+0xF6. */
void FUN_0601e5ac(u8 *obj, const u16 *table, u16 slot)
{
    u16 idx;
    u8 *desc;

    idx = table[slot];
    if (idx == 0xFFFFu) {
        CALL_0601E61A(obj + 20);
        return;
    }

    desc = FUN_0600c108(obj + 20);
    FUN_06007ac8(*(u16 *)(obj + 0xF4), *(s16 *)(obj + 0xF6),
                 *(u32 *)(desc + 4) + ((u32)idx << 5));
}
