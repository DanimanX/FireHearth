/* ROM 0x0600AC00 */
// @func 0x0600AC00 DECOMPILED
#include "sh2.h"

/* Projects an entity's 3D coordinates (at offsets +0x1C..+0x24) to 2D screen
 * coordinates via FUN_0600bf50 and renders a 2-digit value (signed byte at
 * +0x92) and a clamped 3-digit value (signed byte at +0x89, clamped >= 0)
 * using FUN_060b0514 with digit glyphs offset by *(s16 *)0x060A48EC + 34. */
extern void FUN_0600bf50(s16 *out_x, s16 *out_y, u32 *pos3d);
extern void FUN_060b0514(s32 a0, s32 a1, s32 a2, u32 a3, s32 glyph, s16 *xy, u32 a6);

#define G_GLYPH_BASE (*(volatile s16 *)0x060A48EC)

void FUN_0600ac00(u8 *ent)
{
    s16 sx;
    s16 sy;
    s16 val2;
    s16 val1;
    s32 base;
    u32 pos3d[3];
    struct { s16 x; s16 y; } xy;

    val1 = (s16)(s8)ent[0x92];
    val2 = ((s8)ent[0x89] < 0) ? 0 : (s16)(s8)ent[0x89];

    pos3d[0] = *(u32 *)(ent + 28);
    pos3d[1] = *(u32 *)(ent + 32);
    pos3d[2] = *(u32 *)(ent + 36);

    FUN_0600bf50(&sx, &sy, pos3d);

    base = (s32)G_GLYPH_BASE + 34;

    xy.x = (s16)(sx - 8);
    xy.y = sy;
    FUN_060b0514(0x03BF, 0, 0x0080, 0x0000FFFF, (val1 / 10) + base, &xy.x, 0x0000FFFF);

    xy.x = sx;
    FUN_060b0514(0x03BF, 0, 0x0080, 0x0000FFFF, (val1 % 10) + base, &xy.x, 0x0000FFFF);

    xy.x = (s16)(sx - 16);
    xy.y = (s16)(sy + 10);
    FUN_060b0514(0x03BF, 0, 0x0080, 0x0000FFFF, (val2 / 100) + base, &xy.x, 0x0000FFFF);

    xy.x = (s16)(sx - 8);
    FUN_060b0514(0x03BF, 0, 0x0080, 0x0000FFFF, ((val2 / 10) % 10) + base, &xy.x, 0x0000FFFF);

    xy.x = sx;
    FUN_060b0514(0x03BF, 0, 0x0080, 0x0000FFFF, (val2 % 10) + base, &xy.x, 0x0000FFFF);
}
