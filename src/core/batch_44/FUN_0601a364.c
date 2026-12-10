/* ROM 0x0601A364 */
// @func 0x0601A364 DECOMPILED
#include "sh2.h"

extern void FUN_0600c024(s16 *out_x, s16 *out_y, s32 dx, s32 dy, s32 dz);
extern s32  FUN_060b1b94(s32 a, s32 b);
extern void FUN_060b022c(u16 a, u16 b, u16 c, s16 (*pts)[2], u32 d);

#define G_CAM_X (*(volatile s32 *)0x060A1458)
#define G_CAM_Y (*(volatile s32 *)0x060A145C)

void FUN_0601a364(u8 *obj)
{
    s16 sx;
    s16 sy;
    s16 pts[4][2];
    s32 x0;
    s32 w;
    s32 y0;
    s32 h;
    s32 scale_x;
    s32 scale_y;
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;

    FUN_0600c024(&sx, &sy,
                 *(volatile s32 *)(obj + 28) - G_CAM_X,
                 *(volatile s32 *)(obj + 32) - G_CAM_Y,
                 0);

    x0 = (s32)0xFFF40000L;
    w  = (s32)0x00170000L;
    y0 = (s32)0xFFF40000L;
    h  = (s32)0x000F0000L;

    if ((*(volatile u16 *)(obj + 0x80) & 0x40U) != 0) {
        scale_x = *(volatile s32 *)(obj + 0xB0);
        if (scale_x != 0) {
            x0 = FUN_060b1b94(x0, scale_x);
            w  = FUN_060b1b94(w, scale_x);
        }
        scale_y = *(volatile s32 *)(obj + 0xB4);
        if (scale_y != 0) {
            y0 = FUN_060b1b94(y0, scale_y);
            h  = FUN_060b1b94(h, scale_y);
        }
    }

    left   = (s16)(sx + (s16)((u32)(x0 + 0x8000) >> 16));
    right  = (s16)(left + (s16)((u32)(w + 0x8000) >> 16));
    top    = (s16)(sy + (s16)((u32)(y0 + 0x8000) >> 16));
    bottom = (s16)(top + (s16)((u32)(h + 0x8000) >> 16));

    pts[0][0] = right;
    pts[0][1] = top;
    pts[1][0] = right;
    pts[1][1] = bottom;
    pts[2][0] = left;
    pts[2][1] = bottom;
    pts[3][0] = left;
    pts[3][1] = top;

    FUN_060b022c(0x03C1, 0x00C0, 0x53C7, pts, 0x0000FFFFU);

    x0 = (s32)0xFFF80000L;
    w  = (s32)0x000F0000L;
    y0 = (s32)0xFFF80000L;
    h  = (s32)0x00070000L;

    if ((*(volatile u16 *)(obj + 0x80) & 0x40U) != 0) {
        scale_x = *(volatile s32 *)(obj + 0xB0);
        if (scale_x != 0) {
            x0 = FUN_060b1b94(x0, scale_x);
            w  = FUN_060b1b94(w, scale_x);
        }
        scale_y = *(volatile s32 *)(obj + 0xB4);
        if (scale_y != 0) {
            y0 = FUN_060b1b94(y0, scale_y);
            h  = FUN_060b1b94(h, scale_y);
        }
    }

    left   = (s16)(sx + (s16)((u32)(x0 + 0x8000) >> 16));
    right  = (s16)(left + (s16)((u32)(w + 0x8000) >> 16));
    top    = (s16)(sy + (s16)((u32)(y0 + 0x8000) >> 16));
    bottom = (s16)(top + (s16)((u32)(h + 0x8000) >> 16));

    pts[0][0] = right;
    pts[0][1] = top;
    pts[1][0] = right;
    pts[1][1] = bottom;
    pts[2][0] = left;
    pts[2][1] = bottom;
    pts[3][0] = left;
    pts[3][1] = top;

    FUN_060b022c(0x03C1, 0x00C0, 0x53C7, pts, 0x0000FFFFU);
}
