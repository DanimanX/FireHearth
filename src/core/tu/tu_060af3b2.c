/* Translation unit tu_060af3b2 (0x060AF3B2..0x060AF4A4, 242 bytes)
 *
 * VDP1 erase data/region configuration and VDP1 status busy-wait.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060af3b2 (138B): DECOMPILED (PARTIAL 81% of 69 insns; constant RAM
 *                          addresses fold 0x060C5522/0x060C5524 via add #6
 *                          instead of retail's separate extern linker symbols)
 *   - FUN_060af43c  (16B): DECOMPILED (CLOSE 100%: 7/7 insns identical; only
 *                          the PC-relative mov.l displacement for 0x25D00010
 *                          differs because retail's pool is offset by an
 *                          unlisted 20B function at 0x060AF44C and 3 earlier
 *                          pool words at 0x060AF460..0x060AF468)
 */
#include "sh2.h"

#define G_060C5518 (*(volatile u16 *)0x060C5518)
#define G_060C551A (*(volatile u16 *)0x060C551A)
#define G_060C551C (*(volatile u16 *)0x060C551C)
#define G_060C551E (*(volatile u16 *)0x060C551E)
#define G_060C5520 (*(volatile u16 *)0x060C5520)
#define G_060C5522 (*(volatile u16 *)0x060C5522)
#define G_060C5524 (*(volatile u16 *)0x060C5524)
#define G_060C5526 (*(volatile u16 *)0x060C5526)
#define G_060C3BD0 (*(volatile u16 *)0x060C3BD0)

#define VDP1_EWDR  (*(volatile u16 *)0x25D00006)
#define VDP1_EWLR  (*(volatile u16 *)0x25D00008)
#define VDP1_EWRR  (*(volatile u16 *)0x25D0000A)
#define VDP1_EDSR  (*(volatile u16 *)0x25D00010)

/* ROM 0x060AF3B2 */
// @func 0x060AF3B2 DECOMPILED
void FUN_060af3b2(u16 eraseData, u16 leftX, u16 topY, u16 rightX, u16 botY)
{
    G_060C551C = eraseData;
    G_060C551E = leftX;
    G_060C5520 = topY;
    G_060C5522 = rightX;
    G_060C5524 = botY;
    VDP1_EWDR = eraseData;

    if (G_060C5526) {
        leftX >>= 4;
    } else {
        leftX >>= 3;
    }
    if (G_060C3BD0) {
        topY >>= 1;
    }
    G_060C5518 = (u16)((leftX << 9) + topY);
    VDP1_EWLR = G_060C5518;

    rightX++;
    if (G_060C5526) {
        rightX >>= 4;
    } else {
        rightX >>= 3;
    }
    if (G_060C3BD0) {
        botY >>= 1;
    }
    G_060C551A = (u16)((rightX << 9) + botY);
    VDP1_EWRR = G_060C551A;
}

/* ROM 0x060AF43C */
// @func 0x060AF43C DECOMPILED
void FUN_060af43c(void)
{
    while ((VDP1_EDSR & 2u) == 0) {
    }
}
