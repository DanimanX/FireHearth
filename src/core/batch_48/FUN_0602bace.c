/* ROM 0x0602BACE */
// @func 0x0602BACE DECOMPILED
#include "sh2.h"

/* Samples terrain/tile attributes at an entity's base and elevated positions
 * via FUN_0600bfd6 and FUN_0602ba5c, optionally notifies FUN_0601b76c /
 * FUN_0601b7b0 when flags at +0x48 match 0x0101, updates layer bytes (+0x4C
 * and +0x74), and stores surface classification codes into +0x8E and +0x8F. */
extern void FUN_0600bfd6(s32 *out_x, s32 *out_y, s32 x, s32 y, s32 z);
extern u32  FUN_0602ba5c(s16 tx, s16 ty, s32 layer);
extern void FUN_0601b76c(u32 attr, u16 id);
extern void FUN_0601b7b0(u32 attr, u16 id);

#define G_MODE_4814 (*(volatile s8 *)0x060A4814)

void FUN_0602bace(u8 *ent)
{
    s32 ox;
    s32 oy;
    u32 attr0;
    u32 attr1;
    u32 layer_bits;
    u8 val_a;
    u8 val_b;
    u16 flags;

    FUN_0600bfd6(&ox, &oy, *(s32 *)(ent + 8), *(s32 *)(ent + 12), 0);
    attr0 = FUN_0602ba5c((s16)((u32)(ox + 0x8000) >> 16),
                         (s16)((u32)(oy + 0x8000) >> 16),
                         (s32)(s8)ent[76]);

    flags = *(u16 *)(ent + 72);
    if ((flags & 0x0101) != 0) {
        FUN_0601b76c(attr0, *(u16 *)(ent + 2));
    }

    layer_bits = (attr0 >> 28) & 3;
    if (layer_bits != 0) {
        ent[76] = (u8)(layer_bits - 1);
        ent[116] = (u8)(layer_bits - 1);
    }

    flags = *(u16 *)(ent + 72);
    if ((flags & 0x0107) != 0) {
        if (G_MODE_4814 != 0) {
            val_a = 96;
            val_b = 112;
        } else {
            val_a = 32;
            val_b = 64;
        }
    } else {
        val_a = 48;
        val_b = 64;
    }

    FUN_0600bfd6(&ox, &oy, *(s32 *)(ent + 8), *(s32 *)(ent + 12), *(s32 *)(ent + 16));
    attr1 = FUN_0602ba5c((s16)((u32)(ox + 0x8000) >> 16),
                         (s16)((u32)(oy + 0x8000) >> 16),
                         (s32)(s8)ent[76]);

    if ((*(u16 *)(ent + 72) & 0x0101) != 0) {
        FUN_0601b7b0(attr1, *(u16 *)(ent + 2));
    }

    switch ((attr1 >> 30) & 3) {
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
    default:
        break;
    }

    switch ((attr0 >> 30) & 3) {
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
    default:
        break;
    }
}
