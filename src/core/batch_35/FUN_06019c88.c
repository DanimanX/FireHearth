/* ROM 0x06019C88 */
// @func 0x06019C88 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b1b94(s32 a, s32 b);
extern s32 FUN_06017d86(u32 tile);

#define G_060A4858 (*(volatile u8  *)0x060A4858)
#define G_0609AB0B (*(volatile u8  *)0x0609AB0B)
#define SIN_TABLE  ((const s32     *)0x06056AF0)
#define DIR_TABLE  ((const u16     *)0x06058150)

/* Advances an object's X/Z velocity components (offsets 52 and 56) using the
 * fixed-point sine table at 0x06056AF0 and FUN_060b1b94.  When the surface
 * flag 0x0609AB0B is set and the current tile passes FUN_06017d86, adds
 * 0xCCCC boost along the tile's directional angle from 0x06058150. */
void FUN_06019c88(u8 *obj)
{
    s32 spd_x;
    s32 spd_z;
    u16 angle;
    u16 cos_angle;
    s8 idx;
    u32 tile;

    if (G_060A4858 != 0) {
        return;
    }

    if (*(s32 *)(obj + 276) < 32) {
        spd_x = 0;
        spd_z = 0;
    } else {
        spd_x = 0x4CCC;
        spd_z = 0x4CCC;
    }

    if (G_0609AB0B == 0) {
        angle = *(u16 *)(obj + 282);
        *(s32 *)(obj + 52) += FUN_060b1b94(SIN_TABLE[angle >> 6], spd_x);
        cos_angle = (u16)(16384 - (s16)angle);
        *(s32 *)(obj + 56) += FUN_060b1b94(-SIN_TABLE[cos_angle >> 6], spd_z);
        return;
    }

    idx = *(s8 *)(obj + 250);
    tile = (*(u32 *)(0x0609AB34u + (s32)(s8)(idx * 36))) & 0x7Fu;
    if (FUN_06017d86(tile) != 0) {
        angle = DIR_TABLE[tile & 7u];
        spd_x += 0x0000CCCC;
        spd_z += 0x0000CCCC;
        *(s32 *)(obj + 52) += FUN_060b1b94(SIN_TABLE[angle >> 6], spd_x);
        cos_angle = (u16)(16384 - (s16)angle);
        *(s32 *)(obj + 56) += FUN_060b1b94(-SIN_TABLE[cos_angle >> 6], spd_z);
    } else {
        angle = *(u16 *)(obj + 282);
        *(s32 *)(obj + 52) += FUN_060b1b94(SIN_TABLE[angle >> 6], spd_x);
        cos_angle = (u16)(16384 - (s16)angle);
        *(s32 *)(obj + 56) += FUN_060b1b94(-SIN_TABLE[cos_angle >> 6], spd_z);
    }
}
