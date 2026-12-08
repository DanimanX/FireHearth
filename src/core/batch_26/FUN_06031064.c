/* ROM 0x06031064 */
// @func 0x06031064 DECOMPILED
#include "sh2.h"

/* SMPC round trip that publishes two 16-bit flags.
 *
 *   0x06031070  while ((*(u8 *)0x20100063 & 1) == 1) ;   -- wait, SF bit 0
 *   0x0603107E  *(u8 *)0x20100063 = 1;                   -- start
 *   0x06031080  *(u8 *)0x2010001F = 26;                  -- COMREG = command 26
 *   0x06031082  while ((*(u8 *)0x20100063 & 1) != 0) ;
 *   0x0603108C  r3 = *(u32 *)0x06000358 (RAM vector, see
 *               src/core/batch_13/FUN_0600ae10.c), called as
 *               f(0x00200000, 0x00204000, 0x060A49B0)
 *   0x06031098  flags = 0;
 *               for (i = 0; i < 2; i++)
 *                   if (*(u16 *)(0x060A49B0 + i * 4) != 0) flags |= i;
 *   0x060310B4  while ((*(u8 *)0x20100063 & 1) == 1) ;   -- same wait
 *   0x060310C2  *(u8 *)0x20100063 = 1;
 *   0x060310C4  *(u8 *)0x2010001F = 25;                  -- COMREG = command 25
 *   0x060310C6  while ((*(u8 *)0x20100063 & 1) != 0) ;
 *   0x060310CE  return flags;
 *
 * All four waits test bit 0 after `extu.b`, and the loop bound (r6 = 2) is
 * materialised with `mov #2,r6` right after the counter is cleared. */
#define G_20100063 (*(volatile u8 *)0x20100063)
#define G_2010001F (*(volatile u8 *)0x2010001F)
#define G_06000358 (*(volatile u32 *)0x06000358)
#define G_060A49B0 0x060A49B0u

u32 FUN_06031064(void)
{
    u32 flags;
    u32 i;

    while ((G_20100063 & 1) == 1)
        ;
    G_20100063 = 1;
    G_2010001F = 26;
    while ((G_20100063 & 1) != 0)
        ;
    ((void (*)(u32, u32, u32))G_06000358)(0x00200000, 0x00204000, 0x060A49B0);
    flags = 0;
    for (i = 0; i < 2; i++)
        if (*(volatile u16 *)(G_060A49B0 + i * 4) != 0)
            flags |= i;
    while ((G_20100063 & 1) == 1)
        ;
    G_20100063 = 1;
    G_2010001F = 25;
    while ((G_20100063 & 1) != 0)
        ;
    return flags;
}
