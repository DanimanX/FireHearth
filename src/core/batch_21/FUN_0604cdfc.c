/* ROM 0x0604CDFC */
// @func 0x0604CDFC DECOMPILED
#include "sh2.h"

/* Allocates/attaches the child object for the record at r4.
 *
 *   pool 0x0604CEA4 = 0x06007F60        -> r0 = child (`jsr` delay `mov r4,r13`
 *        keeps the parent in r13)
 *   word 0x0604CE94 = 0x00EC            -> child and parent are cross-linked:
 *        `mov.l r14,@(r0,r13)` = parent[0xEC] = child
 *        `mov.l r13,@(r0,r14)` = child[0xEC]  = parent
 *   word 0x0604CE96 = 0x0200            -> argument 2 of FUN_0600B07C
 *   pool 0x0604CEA8 = 0x0600B07C        -> called with r4 = child+20,
 *        r5 = 0x0200, r6 = 0, r7 = 0, and a pushed 0 as the 5th argument
 *        (`mov.l r12,@-r15` with r12 = 0; `add #4,r15` pops it again)
 *   `mov #11,r0 / mov.b r0,@(12,r14)`   -> child[12] = 11
 *   pool 0x0604CEAC = 0x060810F0        -> FUN_0600AFFC(child+20, ptr)
 *   pool 0x0604CEB4 = 0x060811AC, pool 0x0604CEB8 = 0x0600B006
 *                                       -> FUN_0600B006(child+20, ptr)
 *   word 0x0604CE98 = 0x0080            -> `mov.w @(r0,r14),r2 / or #4 /
 *        mov.w r2,@(r0,r14)`: flags at child[0x80] get bit 2; then
 *        `add #25,r0` = 0xA5 -> parent[0x80 + 25] = 0.
 * r0 is never read after the calls, so the routine is void. */
extern u8 *FUN_06007f60(u32 parent);
extern void FUN_0600b07c(u8 *p, u16 a, u16 b, u32 c, u32 d);
extern void FUN_0600affc(u8 *p, u32 v);
extern void FUN_0600b006(u8 *p, u32 v);

void FUN_0604cdfc(u8 *parent)
{
    u8 *child = FUN_06007f60((u32)parent);

    *(vu32 *)(parent + 0xEC) = (u32)child;
    *(vu32 *)(child + 0xEC) = (u32)parent;
    FUN_0600b07c(child + 20, 0x0200, 0, 0, 0);
    child[12] = 11;
    FUN_0600affc(child + 20, 0x060810F0u);
    FUN_0600b006(child + 20, 0x060811ACu);
    *(vu16 *)(child + 0x80) |= 4;
    parent[0x80 + 25] = 0;
}
