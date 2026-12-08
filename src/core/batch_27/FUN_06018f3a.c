/* ROM 0x06018F3A */
// @func 0x06018f3a DECOMPILED
#include "sh2.h"

/* Walks three halfword slots at 0x0605DBA8 (r13 indexes the lookup calls,
 * r12 indexes the follow-up calls, both advance by 2 while `cmp/hs r10,r13`
 * (r13 >= r10, r10 = base+6) is false) and tears down each chain:
 *
 *   p = FUN_06007eb6(slot, 0, 0);
 *   while (p != 0) {
 *       FUN_06007ffc(p);                  -- `jsr @r11`, r4 = r14
 *       if (p->w04 == 0) break;           -- `mov.l @(4,r14),r0`
 *       p = FUN_06007e92(slot, 0, p->w04);-- r5 = 0, r6 = p->w04
 *   }
 *
 * r14 (the current node) survives the calls because it is callee-saved; the
 * first call's arguments (r5 = r6 = 0) are set before the `jsr`, the slot
 * halfword is loaded in its delay slot.
 *
 * Afterwards four flags are cleared: bytes 0x0609AB06, 0x0609AB07,
 * 0x0609AB08 and the halfword 0x0609AB0E (all with r4 = 0). */
#define G_0609AB06 (*(volatile u8 *)0x0609AB06)
#define G_0609AB07 (*(volatile u8 *)0x0609AB07)
#define G_0609AB08 (*(volatile u8 *)0x0609AB08)
#define G_0609AB0E (*(volatile u16 *)0x0609AB0E)

extern u32 FUN_06007eb6(u32 a, u32 b, u32 c);
extern u32 FUN_06007e92(u16 a, u16 b, u32 c);
extern void FUN_06007ffc(u32 p);

void FUN_06018f3a(void)
{
    s16 *slots = (s16 *)0x0605DBA8;
    u32 p;
    s32 i;

    for (i = 0; i < 3; i++) {
        p = FUN_06007eb6((u32)slots[i], 0, 0);
        while (p != 0) {
            FUN_06007ffc(p);
            if (*(volatile u32 *)(p + 4) == 0)
                break;
            p = FUN_06007e92((u16)slots[i], 0, *(volatile u32 *)(p + 4));
        }
    }

    G_0609AB06 = 0;
    G_0609AB07 = 0;
    G_0609AB08 = 0;
    G_0609AB0E = 0;
}
