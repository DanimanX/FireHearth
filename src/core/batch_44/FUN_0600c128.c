/* ROM 0x0600C128 */
// @func 0x0600C128 DECOMPILED
#include "sh2.h"

extern void FUN_0600bf50(s16 *out_x, s16 *out_y, u32 *vec);
extern void FUN_060b0514(u16 a, s32 b, u16 c, u32 d, s32 tile, s16 *pos, u32 e);
extern s32  FUN_060acf68(u32 val);

#define G_TILE_BASE (*(volatile s16 *)0x060A48EC)
#define G_TABLE     ((const u32 *)0x06058130)

void FUN_0600c128(u8 *obj)
{
    s16 sx;
    s16 sy;
    s16 val;
    s16 pos[2];
    u32 vec[3];
    s32 base_tile;
    u8 idx;
    u8 dig;

    val = *(volatile s16 *)(obj + 0);
    vec[0] = *(volatile u32 *)(obj + 8);
    vec[1] = *(volatile u32 *)(obj + 12);
    vec[2] = *(volatile u32 *)(obj + 16);

    FUN_0600bf50(&sx, &sy, vec);

    base_tile = (s32)G_TILE_BASE + 34;

    pos[0] = (s16)(sx - 16);
    pos[1] = (s16)(sy - 8);
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + ((s32)val / 1000), pos, 0x0000FFFFU);

    pos[0] = (s16)(sx - 8);
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + (((s32)val / 100) % 10), pos, 0x0000FFFFU);

    pos[0] = sx;
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + (((s32)val / 10) % 10), pos, 0x0000FFFFU);

    pos[0] = (s16)(sx + 8);
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + ((s32)val % 10), pos, 0x0000FFFFU);

    pos[0] = (s16)(sx - 16);
    pos[1] = (s16)(sy + 2);
    dig = (u8)FUN_060acf68(G_TABLE[(*(volatile s8 *)(obj + 0x8E)) >> 4]);
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + (s32)dig, pos, 0x0000FFFFU);

    pos[0] = (s16)(pos[0] + 12);
    idx = *(volatile u8 *)(obj + 0x85);
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + (s32)idx, pos, 0x0000FFFFU);

    pos[0] = (s16)(pos[0] + 12);
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + (s32)(*(volatile s8 *)(obj + 0x4C)), pos, 0x0000FFFFU);
}
