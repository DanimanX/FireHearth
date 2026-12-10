/* ROM 0x0603F664 */
// @func 0x0603F664 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b1c0c(s32 angle);

void FUN_0603f664(s16 *rect, s16 cur, s16 total)
{
    s32 angle;
    s32 scale;
    s16 h;
    s16 w;
    s32 y0;
    s32 x0;

    angle = ((s32)cur * 0x005A0000) / (s32)total;
    scale = FUN_060b1c0c(angle);

    h = (s16)((u32)(((s32)(rect[3] - rect[1] + 1) * scale) + 0x8000) >> 16);
    y0 = ((s32)(rect[3] + rect[1] + 1) / 2) - ((s32)h / 2);
    rect[5] = (s16)y0;
    rect[7] = (s16)(y0 + h - 1);

    w = (s16)((u32)(((s32)(rect[2] - rect[0] + 1) * scale) + 0x8000) >> 16);
    x0 = ((s32)(rect[2] + rect[0] + 1) / 2) - ((s32)w / 2);
    rect[4] = (s16)x0;
    rect[6] = (s16)(x0 + w - 1);
}
