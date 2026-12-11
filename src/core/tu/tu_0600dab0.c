/* Translation unit tu_0600dab0 (0x0600DAB0..0x0600DFB4, 1284 bytes) */
#include "sh2.h"

extern void FUN_0600affc(u32 p, u32 v);
extern void FUN_0600b006(u32 p, u32 v);
extern void FUN_0600b07c(u32 p, u16 a, u16 b, u32 c, u32 d);
extern u16  FUN_0600c338(u8 *a, u8 *b);
extern void FUN_060164e8(u8 *other);

#define G_060A4928         (*(volatile u32 *)0x060A4928)
#define G_06083F40         (*(volatile s8 *)0x06083F40)
#define G_060A4856         (*(volatile u8 *)0x060A4856)
#define G_060A13D2         (*(volatile u16 *)0x060A13D2)
#define G_060BFBBC         (*(volatile u16 *)0x060BFBBC)
#define DIR_TABLE_06058160 ((const s8 *)0x06058160)

/* @func 0x0600DAB0 DECOMPILED */
void FUN_0600dab0(u32 p)
{
    FUN_0600affc(p + 20, 0x06058490);
    FUN_0600b006(p + 20, 0x060584b0);
    FUN_0600b07c(p + 20, 8, 0, 0x060584d0, 0x060584e0);
}

/* @func 0x0600DB12 DECOMPILED */
s32 FUN_0600db12(u8 *ent)
{
    u8  *other;
    s32  angle;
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
        && ((*(s16 *)(other + 92) & 1) == 1)
        && *(u32 *)(other + 36) == 0
        && *(s8 *)(ent + 250) == 0) {
        angle = (s32)(u16)FUN_0600c338(ent, other);
        dir = (s32)DIR_TABLE_06058160[((angle + 0x2000) & 0x0000C000) >> 13];
        if ((s32)other[24] != dir) {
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

/* @func 0x0600DC38 DECOMPILED */
s32 FUN_0600dc38(u8 *obj)
{
    u8 *child = *(u8 **)(obj + 112);

    if (child == (u8 *)0)
        return 0;
    if (*(s16 *)(child + 92) & 1) {
        s32 v = (s32)(u16)FUN_0600c338(child, obj);

        v = (v + 0x2000) & 0x0000C000;
        v = v >> 13;
        if ((s32)DIR_TABLE_06058160[v] == (s32)obj[24])
            return 1;
    }
    if (*(s16 *)(child + 92) & 32)
        return 1;
    return 0;
}
