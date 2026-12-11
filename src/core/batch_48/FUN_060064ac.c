/* ROM 0x060064AC */
// @func 0x060064AC DECOMPILED
#include "sh2.h"

/* Renders a debug frame-timing bar graph using FUN_060b00b8: draws a baseline
 * marker at y=160 (x=7..11), then two vertical bars at x=8 and x=10 derived
 * from VDP2 counter/frame-delta pairs, splitting at height >= 64 into a
 * secondary color (0x53C9) above the threshold. */
extern void FUN_060b00b8(s32 a0, u16 a1, s16 a2, s16 *pts, u32 a4);

#define G_PTR_57AF0 (*(volatile u16 * volatile *)0x06057AF0)
#define G_PTR_57AF4 (*(volatile u16 * volatile *)0x06057AF4)
#define G_CNT_1418  (*(volatile s16 *)0x060A1418)
#define G_CNT_142C  (*(volatile s16 *)0x060A142C)
#define G_RAW_3F74  (*(volatile u16 *)0x06083F74)
#define G_CNT_3F76  (*(volatile s16 *)0x06083F76)
#define G_CNT_3F78  (*(volatile s16 *)0x06083F78)

void FUN_060064ac(void)
{
    struct {
        s16 x;
        s16 y;
    } pts[2];
    s16 tmp_y;
    u16 raw;
    u16 h;
    s32 diff;
    u16 dummy;

    dummy = *G_PTR_57AF0;
    (void)dummy;

    pts[0].x = 7;
    pts[1].x = 11;
    pts[0].y = 160;
    pts[1].y = 160;
    FUN_060b00b8(0x03BF, 0x08C0, 0x53CF, (s16 *)pts, 0x0000FFFF);

    raw = (u16)(*G_PTR_57AF4 & 0x03FF);
    if (raw >= 224) {
        h = 8;
    } else {
        h = (u16)(((s32)raw + 32) >> 2);
    }
    diff = (s32)G_CNT_1418 - (s32)G_CNT_142C;
    h = (u16)(h + (diff << 6));
    if (h > 224) {
        h = 224;
    }

    pts[0].x = 8;
    pts[1].x = 8;
    pts[0].y = 224;
    tmp_y = (s16)(224 - h);
    if (h >= 64) {
        pts[1].y = 161;
    } else {
        pts[1].y = tmp_y;
    }
    FUN_060b00b8(0x03BF, 0x08C0, 0x53CF, (s16 *)pts, 0x0000FFFF);

    if (h >= 64) {
        pts[0].y = 160;
        pts[1].y = tmp_y;
        FUN_060b00b8(0x03BF, 0x08C0, 0x53C9, (s16 *)pts, 0x0000FFFF);
    }

    raw = (u16)(G_RAW_3F74 & 0x03FF);
    if (raw >= 224) {
        h = 8;
    } else {
        h = (u16)(((s32)raw + 32) >> 2);
    }
    diff = (s32)G_CNT_3F78 - (s32)G_CNT_3F76;
    h = (u16)(h + (diff << 6));
    if (h > 224) {
        h = 224;
    }

    pts[0].x = 10;
    pts[1].x = 10;
    pts[0].y = 224;
    if (h >= 64) {
        pts[1].y = 161;
    } else {
        pts[1].y = (s16)(224 - h);
    }
    FUN_060b00b8(0x03BF, 0x08C0, 0x53CF, (s16 *)pts, 0x0000FFFF);

    if (h >= 64) {
        pts[0].y = 160;
        pts[1].y = (s16)(224 - h);
        FUN_060b00b8(0x03BF, 0x08C0, 0x53C9, (s16 *)pts, 0x0000FFFF);
    }
}
