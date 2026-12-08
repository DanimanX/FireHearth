/* ROM 0x06007F10 */
// @func 0x06007F10 DECOMPILED
#include "sh2.h"

/* Linked-list lookup.
 *   r12 = 0x060A1368 (pool 0x06007F68), a table of 20-byte entries whose
 *         +4 word is a back-pointer.
 *   r7  = r4 (the head, `bra` delay slot), loop head at 0x06007F40.
 * Loop head:
 *   i = (s8)*(u8 *)(p + 15);   (`mov.b @(15,r7),r0`, sign-extended)
 *   i = i * 20;                (`shll2` / `add` / `shll2`)
 *   i = (s8)(u8)i;             (`exts.b` - truncates to a signed byte, so
 *                               indices >= 13 wrap; the ROM really does this)
 *   if (*(u32 *)(0x060A1368 + i + 4) == p) return 0;
 * Body (0x06007F1A), with r4 = (u16)arg2 (`extu.w`) and the `bf/s` delay
 * slot materialising r2 = (u16)arg3 (`extu.w r5,r2`):
 *   c = (u16)*(u16 *)(p + 20);   (`mov.w` then `extu.w`)
 *   if (arg2 == 0) { if (c == arg3) return p; }
 *   else           { if (c == arg3 && (u16)*(u16 *)(p + 22) == arg2)
 *                        return p; }
 *   p = *(u32 *)(p + 4);       (`mov.l @(4,r7),r7`)
 * Both `bra 0x06007F56` exits carry `mov r7,r0`, so the return value is the
 * record pointer; the not-found exit materialises `mov #0,r0` (u32 0). */
u32 FUN_06007f10(u32 head, u32 arg2, u32 arg3)
{
    u32 p = head;

    for (;;) {
        s32 i;

        i = (s8)*(u8 *)(p + 15);
        i = (s8)(u8)(i * 20);
        if (*(u32 *)(0x060A1368 + i + 4) == p)
            return 0;

        if ((u16)arg2 == 0) {
            if ((u16)*(u16 *)(p + 20) == (u16)arg3)
                return p;
        } else {
            if ((u16)*(u16 *)(p + 20) == (u16)arg3 &&
                (u16)*(u16 *)(p + 22) == (u16)arg2)
                return p;
        }
        p = *(u32 *)(p + 4);
    }
}
