/* ROM 0x060086E0 */
// @func 0x060086E0 DECOMPILED
#include "sh2.h"

extern void FUN_0600bf50(s16 *, s16 *, u8 *);
extern s32 FUN_0600b2ac(s16, s16, s32);
extern s32 FUN_0600b302(s16, s32);
extern void FUN_060b022c(s32, s32, u16, s16 *, u32);

void FUN_060086e0(u8 *obj, u16 flag)
{
    s16 *box;
    s16 pad;
    u16 color;
    s16 sx;
    s16 sy;
    s16 pts[8];
    s32 scale_x;
    s32 scale_y;
    s16 x0;
    s16 x1;
    s16 y0;
    s16 y1;

    if (flag == 1) {
        pad = 1;
        color = 0x03C9;
        box = *(s16 **)(obj + 0x50);
    } else {
        pad = 0;
        color = 0x03CD;
        box = *(s16 **)(obj + 0x54);
    }

    FUN_0600bf50(&sx, &sy, obj + 8);
    color = (u16)(color | 0x5000);

    while (box != 0 && box[1] != 0) {
        if (*(u16 *)(obj + 0x6C) & 0x0040) {
            scale_x = *(s32 *)(obj + 0x9C);
        } else {
            scale_x = 0;
        }
        if (*(u16 *)(obj + 0x6C) & 0x0040) {
            scale_y = *(s32 *)(obj + 0xA0);
        } else {
            scale_y = 0;
        }

        x0 = (s16)(sx + FUN_0600b2ac(*(s16 *)(obj + 0x98), box[0], scale_x));
        x1 = (s16)(x0 + FUN_0600b302(box[1], scale_x));
        y0 = (s16)(sy + FUN_0600b2ac(*(s16 *)(obj + 0x9A), box[2], scale_y));
        y1 = (s16)(y0 + FUN_0600b302(box[3], scale_y));

        pts[0] = (s16)(x1 + pad);
        pts[1] = (s16)(y0 - pad);
        pts[2] = (s16)(x1 + pad);
        pts[3] = (s16)(y1 + pad);
        pts[4] = (s16)(x0 - pad);
        pts[5] = (s16)(y1 + pad);
        pts[6] = (s16)(x0 - pad);
        pts[7] = (s16)(y0 - pad);

        FUN_060b022c(0x03C1, 0x00C0, color, pts, 0x0000FFFFU);
        box += 4;
    }
}
