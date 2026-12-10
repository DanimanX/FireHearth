/* ROM 0x0600DB12 */
// @func 0x0600DB12 DECOMPILED
#include "sh2.h"

/* Checks whether the colliding/linked entity at ent+108 is facing `ent` and
 * the action button is pressed. If so, calls FUN_060164e8(other), turns `ent`
 * to face `other`, sets the cooldown byte at ent+250 to 30, and returns 1.
 * Otherwise decrements the cooldown byte (clamped at 0) and returns 0. */
extern u16  FUN_0600c338(u8 *a, u8 *b);
extern void FUN_060164e8(u8 *other);

#define G_060A4928         (*(volatile u32 *)0x060A4928)
#define G_06083F40         (*(volatile s8 *)0x06083F40)
#define G_060A4856         (*(volatile u8 *)0x060A4856)
#define G_060A13D2         (*(volatile u16 *)0x060A13D2)
#define G_060BFBBC         (*(volatile u16 *)0x060BFBBC)
#define DIR_TABLE_06058160 ((const s8 *)0x06058160)

s32 FUN_0600db12(u8 *ent)
{
    u8  *other;
    u32  angle;
    s32  dir;
    s32  opp_dir;
    s8   cd;

    if (G_060A4928 != 0) {
        return 0;
    }
    if (G_06083F40 != 0) {
        return 0;
    }

    other = *(u8 **)(ent + 108);
    if (other != (u8 *)0
        && ((*(u16 *)(other + 92) & 1) == 1)
        && *(u32 *)(other + 36) == 0
        && *(s8 *)(ent + 250) == 0) {
        angle = (u32)(u16)FUN_0600c338(ent, other);
        dir = (s32)DIR_TABLE_06058160[((angle + 0x2000) & 0x0000C000) >> 13];
        if ((s32)(u8)*(u8 *)(other + 24) != dir) {
            return 0;
        }

        G_060A4856 = 1;
        if ((G_060A13D2 & G_060BFBBC) != 0) {
            FUN_060164e8(other);
            opp_dir = (s32)DIR_TABLE_06058160[((angle + 0xA000) & 0x0000C000) >> 13];
            *(s8 *)(ent + 24) = (s8)opp_dir;
            *(s8 *)(ent + 250) = 30;
            return 1;
        }
    }

    cd = (s8)(*(s8 *)(ent + 250) - 1);
    *(s8 *)(ent + 250) = cd;
    if (cd <= 0) {
        *(s8 *)(ent + 250) = 0;
    }
    return 0;
}
