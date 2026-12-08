/* ROM 0x0601654C */
// @func 0x0601654C DECOMPILED
#include "sh2.h"

/* Constructor for the record in r4:
 *   FUN_0600b006(p + 0x14, 0x0605A494);   (r5 = pool word 0x060165B0)
 *   FUN_0600b432(p + 0x28);               (r4 = r14 + 40)
 *   FUN_0600b432(p + 0x34);               (r4 = r14 + 52)
 *   *(u16 *)(p + 0x4C) = 2;               (`mov #76,r0` / `mov.w r2,@(r0,r14)`)
 *   p[0x0C] = 15;                         (`mov #15,r0` / `mov.b`)
 *   p[0x0E] = 0;
 * r5 is only set before the *first* call; the two FUN_0600b432 calls take a
 * single pointer argument, so whatever is left in r5 there is not part of the
 * source. FUN_0600b432 zeroes three consecutive words. Nothing is returned. */
extern void FUN_0600b006(u8 *p, u32 v);
extern void FUN_0600b432(u32 *p);

void FUN_0601654c(u8 *p)
{
    FUN_0600b006(p + 0x14, 0x0605a494);
    FUN_0600b432((u32 *)(p + 0x28));
    FUN_0600b432((u32 *)(p + 0x34));
    *(volatile u16 *)(p + 0x4c) = 2;
    *(volatile u8 *)(p + 0x0c) = 15;
    *(volatile u8 *)(p + 0x0e) = 0;
}
