/* ROM 0x06040FB4 */
// @func 0x06040FB4 DECOMPILED
#include "sh2.h"

/* Tears down the 24-entry list whose base pointer lives at 0x060A6B48 and
 * re-initialises the three 0xA0-byte records at 0x060A6968:
 *
 *   if (*(u32 *)0x060A6B4C == 0) return;
 *   *(u32 *)0x060A6B4C = 0;
 *   p = *(u32 *)0x060A6B48;
 *   for (i = 0; i < 24; i++) FUN_060af91c(p + i);
 *       -- the counter is 24 (`mov #24,r13` in the `bra` delay slot), the
 *          pointer steps by one byte (`add #1,r12` in the `jsr` delay slot)
 *   for (i = 3; i != 0; i--) {           -- r5 = 3, decremented in the loop
 *       *(u32 *)p          = 0;          -- `mov.l r14,@r4` with r14 = 0
 *       *(u16 *)(p + 8)    = 0xFFFF;     -- `mov #-1,r6` / `mov.w r0,@(8,r4)`
 *       *(u16 *)(p + 22)   = 0;
 *       *(u8  *)(p + 0x9C) = 0;          -- offset from the inline half 0x009C
 *       p += 0xA0;                       -- stride from the inline half 0x00A0
 *   }
 *   FUN_06005b24();
 *   FUN_06007ac8(0x340, 96, (u16 *)0x060A6B50);   -- r4 = 0x340 from the inline
 *                                                   half at 0x0604102A, r5 = 96,
 *                                                   r6 = pool 0x06041044
 *
 * The two record fields are written as halfwords (`mov.w`), so 0xFFFF and 0
 * are stored; the byte at +0x9C is written with the zero in r14. */
extern void FUN_060af91c(u32 p);
extern void FUN_06005b24(void);
extern void FUN_06007ac8(u32 a, u32 count, const u16 *src);

#define G_060A6B48 (*(volatile u32 *)0x060A6B48)
#define G_060A6B4C (*(volatile u32 *)0x060A6B4C)
#define G_060A6968 0x060A6968u
#define G_060A6B50 0x060A6B50u

void FUN_06040fb4(void)
{
    u8 *p;
    u8 *base;
    s32 i;

    if (G_060A6B4C == 0)
        return;
    G_060A6B4C = 0;
    base = (u8 *)G_060A6B48;
    for (i = 0; i < 24; i++)
        FUN_060af91c((u32)(base + i));
    p = (u8 *)G_060A6968;
    for (i = 3; i != 0; i--) {
        *(volatile u32 *)p = 0;
        *(volatile u16 *)(p + 8) = 0xFFFF;
        *(volatile u16 *)(p + 22) = 0;
        *(volatile u8 *)(p + 0x9C) = 0;
        p += 0xA0;
    }
    FUN_06005b24();
    FUN_06007ac8(0x340, 96, (const u16 *)G_060A6B50);
}
