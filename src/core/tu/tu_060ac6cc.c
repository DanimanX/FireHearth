/* Translation unit tu_060ac6cc (0x060AC6CC..0x060AC8CC, 512 bytes)
 *
 * VDP2 register/table flush routines, frame state dispatcher, halfword block
 * copy helper, and VDP2 color-RAM mode register update.
 */
#include "sh2.h"

extern void FUN_060ac8cc(void);

#define G_060C34DC (*(u32 *)0x060C34DC)
#define G_060C34E0 (*(u32 *)0x060C34E0)
#define G_060C34E4 ((u16 *)0x060C34E4)
#define G_060C34E8 (*(u32 *)0x060C34E8)
#define G_060C34EC (*(u32 *)0x060C34EC)
#define G_060C3500 (*(u32 *)0x060C3500)
#define G_060C54CC (*(u16 *)0x060C54CC)
#define G_060C54CE (*(u16 *)0x060C54CE)
#define G_060C54D8 (*(u16 *)0x060C54D8)
#define G_060C54DE (*(u16 *)0x060C54DE)

#define P_060C2614 (*(u32 *)0x060C2614)
#define P_060C2618 (*(u32 *)0x060C2618)
#define P_060C261C (*(u32 *)0x060C261C)
#define P_060C2620 (*(u32 *)0x060C2620)
#define P_060C2628 (*(u32 *)0x060C2628)

#define G_060C262C ((u16 *)0x060C262C)

#define CALL_060AC8CC ((void (*)(void))(void *)FUN_060ac8cc)

void FUN_060ac84c(volatile u16 *dst, const volatile u16 *src, u32 n);

/* ROM 0x060AC6CC */
// @func 0x060AC6CC DECOMPILED
void FUN_060ac6cc(void)
{
    if (G_060C34E4[0] != 0 && G_060C34E8 != 0) {
        FUN_060ac84c((u16 *)G_060C34E8, (const u16 *)0x060C280C,
                     G_060C34DC << 1);
        G_060C34E4[0] = 0;
    }
    if (G_060C34E4[1] != 0 && G_060C34EC != 0) {
        FUN_060ac84c((u16 *)G_060C34EC, (const u16 *)0x060C2E74,
                     G_060C34E0 << 1);
        G_060C34E4[1] = 0;
    }

    switch (G_060C54DE) {
    case 2:
        FUN_060ac84c((u16 *)G_060C3500, (const u16 *)0x060C270C, 0x0100);
        break;
    case 1:
        FUN_060ac84c((u16 *)G_060C3500, (const u16 *)0x060C270C, 0x0080);
        break;
    }

    FUN_060ac84c((u16 *)(P_060C2628), (const u16 *)0x060C262C, 40);
    FUN_060ac84c((u16 *)(P_060C2628 + 40), (const u16 *)0x060C2654, 72);
    FUN_060ac84c((u16 *)(P_060C2628 + 112), (const u16 *)0x060C269C, 64);
    FUN_060ac84c((u16 *)(P_060C2628 + 176), (const u16 *)0x060C26DC, 16);
    FUN_060ac84c((u16 *)(P_060C2628 + 192), (const u16 *)0x060C26EC, 32);
}

/* ROM 0x060AC7B2 */
// @func 0x060AC7B2 DECOMPILED
void FUN_060ac7b2(void)
{
    if (G_060C54D8 == 1) {
        FUN_060ac6cc();
        G_060C54D8 = 0;
    } else if (G_060C54D8 == 2) {
        FUN_060ac84c((u16 *)P_060C2614, (const u16 *)P_060C2618,
                     (u32)G_060C54CC << 2);
        FUN_060ac84c((u16 *)P_060C261C, (const u16 *)P_060C2620,
                     (u32)G_060C54CE << 2);
        FUN_060ac6cc();
        G_060C54D8 = 0;
    }
    CALL_060AC8CC();
}

/* ROM 0x060AC84C */
// @func 0x060AC84C MATCHING
void FUN_060ac84c(volatile u16 *dst, const volatile u16 *src, u32 n)
{
    u32 i;

    n >>= 1;
    for (i = 0; i < n; ) {
        i++;
        *dst = *src;
        dst++;
        src++;
    }
}

/* ROM 0x060AC868 */
// @func 0x060AC868 DECOMPILED
void FUN_060ac868(u32 mode)
{
    u16 v;

    if (mode <= 2) {
        v = G_060C262C[7];
        if (mode == 0) {
            v &= 0x0FFF;
        } else if (mode == 1) {
            v = (u16)((v & 0x0FFF) | 0x1000);
        } else {
            v = (u16)((v & 0x0FFF) | 0x2000);
        }
        G_060C262C[7] = v;
    }
    if (G_060C54D8 == 0) {
        G_060C54D8 = 1;
    }
}
