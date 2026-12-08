/* ROM 0x0603A4E8 */
// @func 0x0603a4e8 DECOMPILED
#include "sh2.h"

/* Allocates 192 bytes (0xC0, PC-relative immediate at 0x0603A52A) with
 * FUN_06006648, gets a source address from FUN_06007ba2(0x3A0, immediate at
 * 0x0603A52C) - the allocation result is stored to 0x060A5D68 in that
 * `jsr` delay slot - and copies 96 halfwords (`mov #96,r6`, decremented by 3
 * per pass) three at a time:
 *
 *   do { d[0] = s[0]; d[1] = s[1]; n -= 3; d[2] = s[2]; d += 3; s += 3; }
 *   while (n != 0);
 *
 * The `tst r6,r6` sits between the second and third store, so the last pass
 * (n == 0) still performs its third store.  Nothing is returned. */
#define G_060A5D68 (*(volatile u32 *)0x060A5D68)

extern u32 FUN_06006648(u32 size);
extern u32 FUN_06007ba2(u32 i);

void FUN_0603a4e8(void)
{
    u32 dst;
    u16 *src;
    u16 *d;
    u16 *s;
    u32 n;

    dst = FUN_06006648(0xC0);
    src = (u16 *)FUN_06007ba2(0x3A0);
    G_060A5D68 = dst;

    d = (u16 *)dst;
    s = src;
    n = 96;
    do {
        *d++ = *s++;
        *d++ = *s++;
        n -= 3;
        *d++ = *s++;
    } while (n != 0);
}
