/* Translation unit tu_0602ba5c (0x0602BA5C..0x0602BC70, 532 bytes) */
#include "sh2.h"

extern void FUN_0600bfd6(s32 *out_x, s32 *out_y, s32 x, s32 y, s32 z);
extern void FUN_0601b76c(u32 attr, u16 id);
extern void FUN_0601b7b0(u32 attr, u16 id);

#define G_060A4808 (*(u8 **)0x060A4808)
#define G_060A480C ((u32 **)0x060A480C)
#define G_060BFBD0 (*(s16 *)0x060BFBD0)
#define G_0609D130 (*(u32 *)0x0609D130)
#define G_060A4814 (*(s8 *)0x060A4814)

/* ROM 0x0602BA5C */
/* @func 0x0602BA5C DECOMPILED */
u32 FUN_0602ba5c(s16 x, s16 y, s16 layer)
{
    u8 *row = G_060A4808;
    u32 *entry = G_060A480C[layer];
    s32 scale = 0;
    s32 sy;
    s32 sx;
    u32 v;

    switch (G_060BFBD0) {
    case 0:
        scale = 0x80;
        break;
    case 1:
        scale = 0x100;
        break;
    case 2:
        scale = 64;
        break;
    }

    sy = y;
    if (sy < 0) {
        sy += 15;
    }
    sy >>= 4;
    sy *= scale;

    sx = x;
    if (sx < 0) {
        sx += 15;
    }
    sx >>= 4;

    v = entry[row[sy + sx]];
    G_0609D130 = v;
    return v;
}

/* ROM 0x0602BACE */
/* @func 0x0602BACE DECOMPILED */
void FUN_0602bace(u8 *ent)
{
    s32 ox;
    s32 oy;
    u32 attr0;
    u32 attr1;
    u32 layer_bits;
    u8 val_a;
    u8 val_b;

    FUN_0600bfd6(&ox, &oy, *(s32 *)(ent + 8), *(s32 *)(ent + 12), 0);
    attr0 = FUN_0602ba5c((s16)((u32)(ox + 0x8000) >> 16),
                         (s16)((u32)(oy + 0x8000) >> 16),
                         (s16)(s8)ent[76]);

    if ((*(u16 *)(ent + 72) & 0x0101U) != 0) {
        FUN_0601b76c(attr0, *(u16 *)(ent + 2));
    }

    layer_bits = (attr0 >> 28) & 3U;
    if (layer_bits != 0) {
        ent[76] = (u8)(layer_bits - 1U);
        ent[116] = (u8)(layer_bits - 1U);
    }

    if ((*(u16 *)(ent + 72) & 0x0107U) != 0) {
        val_a = (G_060A4814 != 0) ? 96 : 32;
        val_b = (G_060A4814 != 0) ? 112 : 64;
    } else {
        val_a = 48;
        val_b = 64;
    }

    FUN_0600bfd6(&ox, &oy, *(s32 *)(ent + 8), *(s32 *)(ent + 12), *(s32 *)(ent + 16));
    attr1 = FUN_0602ba5c((s16)((u32)(ox + 0x8000) >> 16),
                         (s16)((u32)(oy + 0x8000) >> 16),
                         (s16)(s8)ent[76]);

    if ((*(u16 *)(ent + 72) & 0x0101U) != 0) {
        FUN_0601b7b0(attr1, *(u16 *)(ent + 2));
    }

    switch ((attr1 >> 30) & 3U) {
    case 0:
        break;
    case 1:
        ent[0x8E] = val_a;
        break;
    case 2:
        ent[0x8E] = val_b;
        break;
    case 3:
        if (*(s32 *)(ent + 16) == 0) {
            ent[0x8E] = val_a;
        }
        break;
    }

    switch ((attr0 >> 30) & 3U) {
    case 0:
        break;
    case 1:
        ent[0x8F] = val_a;
        break;
    case 2:
        ent[0x8F] = val_b;
        break;
    case 3:
        if (*(s32 *)(ent + 16) == 0) {
            ent[0x8F] = val_a;
        }
        break;
    }
}
