/* ROM 0x06019BAE */
// @func 0x06019BAE DECOMPILED
#include "sh2.h"

/* Computes a movement velocity vector (vx, vy) based on the entity's state
 * byte at ent+12, rotates/scales it via FUN_0600d01c, and adds it to the
 * entity's position/velocity fields at ent+52 and ent+56. */
extern s32  FUN_0600d194(s16 input);
extern void FUN_0600d01c(s32 *vx, s32 *vy, s32 dir, s32 scale, s32 flags);

#define G_060A4816 (*(volatile s16 *)0x060A4816)
#define G_060A4818 (*(volatile u16 *)0x060A4818)
#define G_060BFBBC (*(volatile u16 *)0x060BFBBC)

void FUN_06019bae(u8 *ent)
{
    s32 vy;
    s32 vx;
    s8  state;
    s32 dir;

    state = *(s8 *)(ent + 12);
    switch (state) {
    case 4:
    case 5:
    case 6:
        vx = 0x2666;
        vy = 0x2666;
        break;
    case 8:
        vx = 0;
        vy = 0;
        break;
    case 16:
        vx = 0x9998;
        vy = 0x9998;
        break;
    default:
        vx = 0x4CCC;
        vy = 0x4CCC;
        break;
    }

    if (*(s8 *)(ent + 12) != 16) {
        dir = FUN_0600d194(G_060A4816);
        FUN_0600d01c(&vx, &vy, dir, 1, 0);
    } else if ((G_060A4818 & G_060BFBBC) != 0) {
        FUN_0600d01c(&vx, &vy, (s32)*(s8 *)(ent + 24), 1, 0);
    } else {
        vy = 0;
        vx = 0;
    }

    *(s32 *)(ent + 52) += vx;
    *(s32 *)(ent + 56) += vy;
}
