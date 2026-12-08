/* ROM 0x06041974 */
// @func 0x06041974 DECOMPILED
#include "sh2.h"

/* Releases a 24-byte slot of the table at 0x060A6C10.
 *   e = 0x060A6C10 + (u8)(arg * 24): pool 0x06041A30 is the table base,
 *   r14 = arg, `shll` / `add r3` / `shll2` / `shll` build 24*arg and
 *   `extu.b` truncates the byte offset.
 *   p = *(u32 *)(e + 20); when it is zero (`tst r4,r4` / `bt`) there is
 *   nothing to do.
 *   `mov.b @(4,r14),r0` / `cmp/eq #2` selects 1 or 0 (the `bra` at
 *   0x06041996 loads `mov #1,r0` in its delay slot, the fall-through
 *   `mov #0,r0`), stored at p+3.
 *   FUN_0604010A(p) (pool 0x06041A34) with `mov.l @(20,r14),r4` in the
 *   delay slot.
 *   Then `*(u8 *)(e+4) |= 0x80` (`or #128,r0`) and the two words at e and
 *   e+2 are both set to -1 (`mov #-1,r4`; the second store is
 *   `mov.w r0,@(2,r14)`).  void. */
extern u32 FUN_0604010a(u32 p);

void FUN_06041974(u32 a)
{
    u32 e = 0x060A6C10 + (u8)(a * 24);
    u32 p = *(u32 *)(e + 20);

    if (p == 0)
        return;

    *(u8 *)(p + 3) = (*(u8 *)(e + 4) == 2) ? 1 : 0;
    FUN_0604010a(p);
    *(u8 *)(e + 4) = *(u8 *)(e + 4) | 0x80;
    *(u16 *)e = 0xFFFF;
    *(u16 *)(e + 2) = 0xFFFF;
}
