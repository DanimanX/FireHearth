/* ROM 0x060AFD64 */
// @func 0x060AFD64 DECOMPILED
#include "sh2.h"

/* Flushes two pending work-RAM queues: the sprite list described by
 * 0x060C4668/0x060C466C, and the record list described by 0x060C3BF8.
 *
 * Evidence:
 *   pool 0x060AFE84 = 0x060C4668 holds the first count; when it is non-zero,
 *   pool 0x060AFE90 = 0x060C3C66 is r5 and pool 0x060AFE88 = 0x060C466C is
 *   read as r4; `shll2`x3 on both count and index is a *32 stride and
 *   pool 0x060AFE8C = 0x060C3C08 is the base, so the call is
 *   FUN_060a9b60(0x060C3C08 + 0x060C466C * 32, 0x060C3C66, count * 32).
 *   pool 0x060AFE98 = 0x060A9C90 follows with no arguments.
 *   pool 0x060AFE9C = 0x060C3BF8 gates the second half;
 *   0x060AFEA0 = 0x060B770C is called, then 0x060AFEA4 = 0x060C3BEC (count),
 *   0x060C3C08 (base) and 0x060AFEA8 = 0x060C3C60, 0x060C4668,
 *   0x060AFE88 = 0x060C466C and 0x060AFEAC = 0x060C4670 are updated:
 *     0x060C3C60 = 0x060C3C08 + 0x060C3BEC * 32
 *     0x060C4668 = 0
 *     0x060C466C = 0x060C3BEC
 *     0x060C4670 = 0x060C3C66
 *   The routine returns nothing. */
extern void FUN_060a9b60(u32 a, u32 b, u32 c);
extern void FUN_060a9c90(void);
extern void FUN_060b770c(void);

#define G_060C4668 (*(volatile u32 *)0x060C4668)
#define G_060C466C (*(volatile u32 *)0x060C466C)
#define G_060C4670 (*(volatile u32 *)0x060C4670)
#define G_060C3BF8 (*(volatile u32 *)0x060C3BF8)
#define G_060C3BEC (*(volatile u32 *)0x060C3BEC)
#define G_060C3C60 (*(volatile u32 *)0x060C3C60)
#define G_060C3C08 (*(volatile u32 *)0x060C3C08)
#define G_060C3C66 0x060C3C66u

void FUN_060afd64(void)
{
    if (G_060C4668 != 0) {
        FUN_060a9b60(G_060C3C08 + G_060C466C * 32u, G_060C3C66,
                     G_060C4668 * 32u);
        FUN_060a9c90();
    }

    if (G_060C3BF8 != 0) {
        FUN_060b770c();
        G_060C3C60 = G_060C3C08 + G_060C3BEC * 32u;
        G_060C4668 = 0;
        G_060C466C = G_060C3BEC;
        G_060C4670 = G_060C3C66;
    }
}
