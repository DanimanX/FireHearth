/* ROM 0x06019ADC */
// @func 0x06019ADC DECOMPILED
#include "sh2.h"

extern s32 FUN_060b1b94(s32 a, s32 b);
extern s32 FUN_0600c34e(s32 x0, s32 y0, s32 x1, s32 y1);
extern s32 FUN_0600cb56(s32 x0, s32 y0, s32 x1, s32 y1);

/* Computes a projected waypoint (obj+264, obj+268) at distance 0x00200000 from
 * the target object *0x060A481C along its heading angle (offset by -10922 when
 * obj[250] == 2), then stores the heading and pairwise distances at obj+272,
 * obj+276, obj+280, and obj+282. */
void FUN_06019adc(u8 *obj)
{
    u8 *target;
    u16 angle;
    u16 cos_angle;
    s32 tx;
    s32 ty;
    s32 ox;
    s32 oy;
    s32 px;
    s32 py;
    const s32 *sin_tbl;

    target = *(u8 **)0x060A481C;
    angle = *(const u16 *)(0x0605DBCAUL + ((u32)(*(u8 *)(target + 24)) << 1));
    if (*(s8 *)(obj + 250) == 2) {
        angle = (u16)(angle - 10922);
    }

    tx = *(s32 *)(target + 28);
    ty = *(s32 *)(target + 32);
    ox = *(s32 *)(obj + 28);
    oy = *(s32 *)(obj + 32);

    sin_tbl = (const s32 *)0x06056AF0;
    px = tx + FUN_060b1b94(0x00200000L, sin_tbl[angle >> 6]);
    *(s32 *)(obj + 264) = px;

    cos_angle = (u16)(16384 - angle);
    py = ty + FUN_060b1b94(0x00200000L, -sin_tbl[cos_angle >> 6]);
    *(s32 *)(obj + 268) = py;

    *(s16 *)(obj + 282) = (s16)FUN_0600c34e(px, py, *(s32 *)(obj + 28), *(s32 *)(obj + 32));
    *(s32 *)(obj + 272) = FUN_0600cb56(tx, ty, ox, oy);
    *(s32 *)(obj + 276) = FUN_0600cb56(ox, oy, px, py);
    *(s16 *)(obj + 280) = (s16)FUN_0600cb56(tx, ty, px, py);
}
