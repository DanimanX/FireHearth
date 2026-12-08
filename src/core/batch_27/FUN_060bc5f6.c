/* ROM 0x060BC5F6 */
// @func 0x060bc5f6 DECOMPILED
#include "sh2.h"

/* Validates a pair (id, key) and arms the transfer at 0x060C47F8:
 *
 *   if (id != 0x00FF &&                  -- `mov.w` literal at 0x060BC614
 *       *(u8 *)(*(u32 *)0x060C47F8 + 24 + id) != 1)   -- `add #24,r0`
 *       return -7;                       -- `mov #-7,r0` in the rts delay slot
 *   if (*(u32 *)(*(u32 *)0x060C47F8 + 56) != key)
 *       return -9;                       -- `mov #-9,r0`
 *   *(u32 *)(base + 0x304) = 1;          -- r0 = literal at 0x060BC69A (0x0304)
 *   *(u32 *)(base + 0x308) = id;         -- `add #4,r0`, store r4
 *   FUN_060bcff4(&local);                -- r4 = r15 in the `bsr` delay slot
 *   return 0;                            -- `mov #0,r0`
 *
 * base is reloaded from *(u32 *)0x060C47F8 before every use (r6 caches only
 * the address of the global).  The declared size (0x4C) stops before the
 * 0x060BC642 tail; the real routine ends at 0x060BC654. */
#define G_060C47F8 (*(volatile u32 *)0x060C47F8)

extern void FUN_060bcff4(u32 *p);

s32 FUN_060bc5f6(u32 id, u32 key)
{
    u32 base;
    u32 local;

    if (id != 0xFF &&
        *(volatile u8 *)(G_060C47F8 + 24 + id) != 1)
        return -7;

    base = G_060C47F8;
    if (*(volatile u32 *)(base + 56) != key)
        return -9;

    *(volatile u32 *)(base + 0x304) = 1;
    *(volatile u32 *)(base + 0x308) = id;

    FUN_060bcff4(&local);
    return 0;
}
