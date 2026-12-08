/* ROM 0x0604A6A6 */
// @func 0x0604A6A6 DECOMPILED
#include "sh2.h"

extern u32 FUN_0600ce9a(u32 obj, u32 arg);
extern void FUN_0600b006(u32 obj, u32 table);

/* Picks an animation table entry from the difference of two lookup bytes.
 *
 *   p[0xF4] = (u8)FUN_0600ce9a(p, 0);         (r4 = p, r5 = 0)
 *   a = *(u8 *)(0x0607F528 + p[0xF4]);        (`mov.b @(r0,r4)`, then
 *                                              `extu.b`)
 *   b = *(u8 *)(0x0607F528 + p[24]);          (`mov.b @(r0,r4)` + `extu.b`)
 *   d = a - b;                                (`sub r2,r3`)
 *   FUN_0600b006(p + 20, *(u32 *)(0x0607F4EC + (d + 7) * 4));
 *                                             (tail call: `jmp @r3`, with
 *                                              r4 = p + 20 through the
 *                                              `add #20,r4` in the branch
 *                                              delay slot, and r5 loaded by
 *                                              `mov.l @(r0,r5),r5`)
 *
 * `add #7,r5` then `shll2` on the difference is the (d + 7) * 4 index into
 * the pool-table at 0x0607F4EC. The stack slot at sp+0 only holds a spill of
 * the difference. */
void FUN_0604a6a6(u8 *p)
{
    s32 d;

    *(volatile u8 *)(p + 0xF4) = (u8)FUN_0600ce9a((u32)p, 0);

    d = (s32)(u8)*(volatile u8 *)(0x0607F528u +
                                  *(volatile u8 *)(p + 0xF4));
    d = d - (s32)(u8)*(volatile u8 *)(0x0607F528u +
                                      *(volatile u8 *)(p + 24));

    FUN_0600b006((u32)(p + 20),
                 *(volatile u32 *)(0x0607F4ECu + (u32)(d + 7) * 4));
}
