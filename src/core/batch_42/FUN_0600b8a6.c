/* ROM 0x0600B8A6 */
// @func 0x0600B8A6 DECOMPILED
#include "sh2.h"

extern void FUN_0600b642(s16 *info, u32 obj, u32 ofs, s16 a4);
extern s32 FUN_0600ad84(s32 id);
extern s32 FUN_0600ada4(s32 id);
extern void FUN_060b0940(s32 cmd, s16 a1, s16 a2, s16 a3, s32 id, s16 *pts, u32 color);

/* Computes a 4-vertex distorted sprite quad for an entity shadow/projection
 * using 1/3 vertical scaling and submits it to FUN_060b0940, incrementing
 * the draw counter at 0x060A1444. */
void FUN_0600b8a6(u32 obj, u32 ofs, s16 base_x, s16 base_y, s16 a4)
{
    s16 info[4];
    s16 pts[8];
    s32 id;
    s32 width;
    u32 height;
    s32 x0;
    s32 cmd;

    FUN_0600b642(info, obj, ofs, a4);
    id = (s32)info[3];
    width = FUN_0600ad84(id);
    height = (u32)(u16)FUN_0600ada4(id);

    x0 = (s32)base_x + (s32)*(s16 *)(ofs + 0);
    if ((*(u16 *)(obj + 108) & 16) == 0) {
        pts[0] = (s16)x0;
        pts[1] = (s16)((s32)base_y - ((s32)height + (s32)*(s16 *)(ofs + 2)) / 3 + (s32)*(s8 *)(obj + 132));
        pts[2] = (s16)(pts[0] + width);
        pts[3] = pts[1];
        pts[4] = pts[2];
        pts[5] = (s16)((s32)pts[3] + (s32)height / 3);
        pts[6] = pts[0];
    } else {
        pts[0] = (s16)x0;
        pts[1] = (s16)((s32)base_y + (s32)*(s16 *)(ofs + 2) / 3 - (s32)*(s8 *)(obj + 132));
        pts[2] = (s16)(pts[0] + width);
        pts[3] = pts[1];
        pts[4] = pts[2];
        pts[5] = (s16)((s32)pts[3] + (s32)height / 3);
        pts[6] = pts[0];
    }
    pts[7] = pts[5];

    if (*(s8 *)(obj + 76) == 1) {
        cmd = 479;
    } else {
        cmd = 1;
    }

    FUN_060b0940(cmd, info[0], info[1], info[2], id, pts, 0x0000FFFF);
    *(s16 *)0x060A1444 = (s16)(*(s16 *)0x060A1444 + 1);
}
