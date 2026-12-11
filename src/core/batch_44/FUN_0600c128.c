/* ROM 0x0600C128 */
// @func 0x0600C128 DECOMPILED
#include "sh2.h"

typedef struct {
    s16 x;
    s16 y;
} Pos;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Vec3;

extern void FUN_0600bf50(s16 *out_x, s16 *out_y, Vec3 *vec);
extern void FUN_060b0514(u16 a, s32 b, u16 c, u32 d, s32 tile, Pos *pos, u32 e);
extern s32  FUN_060acf68(u32 val);

#define G_TILE_BASE (*(s16 *)0x060A48EC)
#define G_TABLE     ((const u32 *)0x06058130)

void FUN_0600c128(u8 *obj)
{
    s16 sx;
    s16 sy;
    s16 val;
    Vec3 vec;
    Pos pos;
    s32 base_tile;
    u8 dig;

    val = *(s16 *)(obj + 0);
    vec.x = *(u32 *)(obj + 8);
    vec.y = *(u32 *)(obj + 12);
    vec.z = *(u32 *)(obj + 16);

    FUN_0600bf50(&sx, &sy, &vec);

    base_tile = G_TILE_BASE + 34;

    pos.x = sx - 16;
    pos.y = sy - 8;
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + (val / 1000), &pos, 0x0000FFFFU);

    pos.x = sx - 8;
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + ((val / 100) % 10), &pos, 0x0000FFFFU);

    pos.x = sx;
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + ((val / 10) % 10), &pos, 0x0000FFFFU);

    pos.x = sx + 8;
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + (val % 10), &pos, 0x0000FFFFU);

    pos.x = sx - 16;
    pos.y = sy + 2;
    dig = (u8)FUN_060acf68(G_TABLE[(*(s8 *)(obj + 0x8E)) >> 4]);
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + dig, &pos, 0x0000FFFFU);

    pos.x += 12;
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + *(u8 *)(obj + 0x85), &pos, 0x0000FFFFU);

    pos.x += 12;
    FUN_060b0514(0x03C1, 0, 0x0080, 0x0000FFFFU, base_tile + *(s8 *)(obj + 0x4C), &pos, 0x0000FFFFU);
}
