/* ROM 0x0604FF5E */
// @func 0x0604FF5E DECOMPILED
#include "sh2.h"

/* Constructor for a sub-object, same shape as the batch_08 family
 * (src/core/batch_08/FUN_06016514.c) but with the parameter block at
 * 0x06082438:
 *
 *   *(u8  *)(obj + 12) = 2;                 -- `mov #2,r0` / `mov.b r0,@(12,r14)`
 *   FUN_0600b006(obj + 20, 0x06082438);     -- r5 is the pool constant at
 *                                              0x06050000, r4 = obj+20 in the
 *                                              `jsr` delay slot
 *   *(u32 *)(obj + 40) = 0;
 *   *(u32 *)(obj + 44) = 0;
 *   v = (FUN_060b21e6() & 1) + 1;
 *   v = ((v << 2) << 1) + v;                -- `shll2`/`shll`/`add`, i.e. 9*v
 *   v <<= 2;                                -- `shll2`, i.e. 36*v
 *   *(u16 *)(obj + 0xEC) = v;               -- inline half 0x00EC, `add r14,r1`
 *
 * so the stored value is 36 or 72 depending on one bit of the random word. */
extern void FUN_0600b006(u32 obj, u32 table);
extern u32 FUN_060b21e6(void);

#define G_06082438 0x06082438u

void FUN_0604ff5e(u32 obj)
{
    u32 v;

    *(volatile u8 *)(obj + 12) = 2;
    FUN_0600b006(obj + 20, G_06082438);
    *(volatile u32 *)(obj + 40) = 0;
    *(volatile u32 *)(obj + 44) = 0;
    v = (FUN_060b21e6() & 1) + 1;
    v = ((v << 2) << 1) + v;
    v <<= 2;
    *(volatile u16 *)(obj + 0xEC) = (u16)v;
}
