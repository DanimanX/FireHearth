/* Translation unit tu_060274f6 (0x060274F6..0x06027754, 606 bytes) */
#include "sh2.h"

extern u16 FUN_06027150(s32 a, u32 b, s32 c);
extern u32 FUN_06026e82(u32 src, s16 step);
extern u8 *FUN_06027cca(s32 plane, s16 x, s16 y);

/* @func 0x060274F6 DECOMPILED */
void FUN_060274f6(s32 layer, u32 src)
{
    u32 *layer_tbl;
    s16 step;
    u32 base_attr;
    s16 map_idx;
    u16 pal_val;
    u8 *ent;
    s16 g_val;
    s32 offset_arg;
    u8 *rect;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x;
    s16 y;
    u32 tile;
    u8 *dst;
    s8 plane;

    layer_tbl = (u32 *)0x0609BF5C;
    if (layer_tbl[layer] != 0) {
        step = 2;
        map_idx = *(s16 *)0x060BFBCC;
        pal_val = *(u16 *)(0x06068B12U + (s32)(s16)(map_idx * 52) + ((u32)layer << 1));
        ent = (u8 *)(0x060A14E0U + (s32)(s16)(layer * 76));

        if (*(u8 *)(ent + 5) == 1) {
            base_attr = ((u32)pal_val << 4) & 0x0000F000U;
        } else {
            base_attr = ((u32)pal_val << 8) & 0x0000F000U;
            *(u16 *)(ent + 10) |= (u16)(((s32)pal_val >> 3) & 0xE0);
        }

        if (*(u8 *)(ent + 5) == 1) {
            g_val = *(s16 *)0x060A47A8;
            if (g_val == -1) {
                offset_arg = *(s32 *)0x060A16E4 + *(s32 *)0x060A16EC;
            } else {
                offset_arg = (s32)g_val;
            }
        } else {
            offset_arg = *(s32 *)0x060A16E8 + *(s32 *)0x060A16F0;
        }

        base_attr |= (u32)FUN_06027150(1, layer_tbl[layer], offset_arg);
    } else {
        step = 4;
        /* Original reads uninitialized local register before shifting/masking */
        base_attr = 0;
    }

    rect = (u8 *)(0x0609BF78U + (s32)(s16)(layer * 52));
    x0 = *(s16 *)(rect + 4);
    y0 = *(s16 *)(rect + 6);
    x1 = (s16)(x0 + *(s16 *)(rect + 0));
    y1 = (s16)(y0 + *(s16 *)(rect + 2));

    for (y = y0; y < y1; y++) {
        for (x = x0; x < x1; x++) {
            tile = FUN_06026e82(src, step) + base_attr;
            dst = FUN_06027cca(1, x, y);
            if (layer_tbl[layer] != 0) {
                *(u16 *)dst = (u16)tile;
            } else {
                *(u32 *)dst = tile;
            }
        }
    }

    if (*(s16 *)(rect + 8) != 0 && *(s16 *)(rect + 10) != 0) {
        for (y = y0; y < y1; y++) {
            for (x = x0; x < x1; x++) {
                tile = FUN_06026e82(src, step) + base_attr;
                plane = *(s8 *)0x060A16E0;
                if (plane != -1) {
                    dst = FUN_06027cca((s32)plane, x, y);
                    if (layer_tbl[layer] != 0) {
                        *(u16 *)dst = (u16)tile;
                    } else {
                        *(u32 *)dst = tile;
                    }
                }
            }
        }
    }
}

typedef struct {
    u32 m[4][4];
} mat4x4_060276bc;

/* @func 0x060276BC DECOMPILED */
u32 FUN_060276bc(u32 scale, u32 col, u32 row)
{
    mat4x4_060276bc tmp;

    tmp = *(const mat4x4_060276bc *)0x060A7D54;
    return scale * tmp.m[row][col];
}
