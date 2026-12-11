/* Translation unit tu_0601a364 (0x0601A364..0x0601A750, 1004 bytes) */
#include "sh2.h"

extern void FUN_060b03a4(void);

typedef struct {
    s32 x;
    s32 y;
} Cam;

typedef struct {
    s16 x;
    s16 y;
} Point16;

typedef struct {
    u8 pad00[28];
    s32 x;       /* +0x1C (28) */
    s32 y;       /* +0x20 (32) */
    u8 pad24[92];
    u16 flags0;  /* +0x80 (128) */
    u8 pad82[46];
    s32 scale_x; /* +0xB0 (176) */
    s32 scale_y; /* +0xB4 (180) */
} Obj1A;

extern void FUN_0600c024(s16 *out_x, s16 *out_y, s32 dx, s32 dy, s32 dz);
extern s32  FUN_060b1b94(s32 a, s32 b);
extern void FUN_060b022c(u16 a, u16 b, u16 c, Point16 *pts, u32 d);
extern void FUN_060af756(u16 idx, s32 unk, u16 vram_off, s32 w, s32 h, u8 *data);
#define CALL_060b03a4 ((void (*)(u16, u16, u16, Point16 *, u32))(void *)FUN_060b03a4)
extern void FUN_0601a750(void);
extern void FUN_0601aad2(void);

#define G_CAM       ((s32 *)0x060A1458)
#define G_STR_BUF   ((s8 *)0x060A77C0)
#define G_FONT_DATA ((const s8 *)0x0607AF8D)
#define G_CHAR_IDX  (*(u16 *)0x060A1432)
#define G_START_IDX (*(u16 *)0x0609AC38)
#define G_060A48C2  (*(s8 *)0x060A48C2)

/* @func 0x0601A364 DECOMPILED */
void FUN_0601a364(Obj1A *obj)
{
    s16 sx;
    s16 sy;
    Point16 pts[4];
    s32 x0;
    s32 w;
    s32 y0;
    s32 h;
    s32 scale_x;
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;
    Cam *cam;

    cam = (Cam *)0x060A1458;
    FUN_0600c024(&sx, &sy, obj->x - cam->x, obj->y - cam->y, 0);

    x0 = (s32)0xFFF40000L;
    w  = (s32)0x00170000L;
    y0 = (s32)0xFFF40000L;
    h  = (s32)0x000F0000L;

    scale_x = obj->scale_x;
    if (obj->flags0 & 0x40) {
        if (scale_x != 0) {
            x0 = FUN_060b1b94(x0, scale_x);
            w  = FUN_060b1b94(w, obj->scale_x);
        }
        if (obj->scale_y != 0) {
            y0 = FUN_060b1b94(y0, obj->scale_y);
            h  = FUN_060b1b94(h, obj->scale_y);
        }
    }

    left   = (s16)(sx + ((x0 + 0x8000) >> 16));
    right  = (s16)(left + ((w + 0x8000) >> 16));
    top    = (s16)(sy + ((y0 + 0x8000) >> 16));
    bottom = (s16)(top + ((h + 0x8000) >> 16));

    pts[0].x = right;
    pts[0].y = top;
    pts[1].x = right;
    pts[1].y = bottom;
    pts[2].x = left;
    pts[2].y = bottom;
    pts[3].x = left;
    pts[3].y = top;

    FUN_060b022c(0x03C1, 0x00C0, 0x53C7, pts, 0x0000FFFFU);

    x0 = (s32)0xFFF80000L;
    w  = (s32)0x000F0000L;
    y0 = (s32)0xFFF80000L;
    h  = (s32)0x00070000L;

    if (obj->flags0 & 0x40) {
        if (obj->scale_x != 0) {
            x0 = FUN_060b1b94(x0, obj->scale_x);
            w  = FUN_060b1b94(w, obj->scale_x);
        }
        if (obj->scale_y != 0) {
            y0 = FUN_060b1b94(y0, obj->scale_y);
            h  = FUN_060b1b94(h, obj->scale_y);
        }
    }

    left   = (s16)(sx + ((x0 + 0x8000) >> 16));
    right  = (s16)(left + ((w + 0x8000) >> 16));
    top    = (s16)(sy + ((y0 + 0x8000) >> 16));
    bottom = (s16)(top + ((h + 0x8000) >> 16));

    pts[0].x = right;
    pts[0].y = top;
    pts[1].x = right;
    pts[1].y = bottom;
    pts[2].x = left;
    pts[2].y = bottom;
    pts[3].x = left;
    pts[3].y = top;

    FUN_060b022c(0x03C1, 0x00C0, 0x53C7, pts, 0x0000FFFFU);
}

/* @func 0x0601A564 DECOMPILED */
void FUN_0601a564(void)
{
    u8 tile[32];
    s8 *str;
    const s8 *glyph;
    u8 *dst;
    s32 row;
    s32 bit;
    s32 c;
    u8 px;

    G_START_IDX = G_CHAR_IDX;

    str = G_STR_BUF;
    while ((c = *str) != 0) {
        glyph = G_FONT_DATA + ((c - 32) << 3);
        dst = tile;

        for (row = 8; row > 0; row--) {
            for (bit = 7; bit >= 0; bit--) {
                px = ((*glyph) & (1 << bit)) ? 7 : 0;
                if (bit & 1) {
                    *dst = (u8)(px << 4);
                } else {
                    *dst = (u8)(*dst | (px & 0x0F));
                    dst++;
                }
            }
            glyph++;
        }

        FUN_060af756(G_CHAR_IDX++, 0, 0x53D0, 8, 8, tile);
        str++;
    }
}

/* @func 0x0601A6C8 DECOMPILED */
void FUN_0601a6c8(s16 a, s16 b, s16 c, s16 d)
{
    Point16 pts[4];

    pts[0].x = a;
    pts[0].y = b;
    pts[1].x = c;
    pts[1].y = pts[0].y;
    pts[2].x = pts[1].x;
    pts[2].y = d;
    pts[3].x = pts[0].x;
    pts[3].y = pts[2].y;

    CALL_060b03a4(0x03C1, 0x00C0, 0x53F0, pts, 0xFFFF);
}

/* @func 0x0601A712 DECOMPILED */
void FUN_0601a712(void)
{
    if (G_060A48C2 == 1) {
        FUN_0601a750();
    }
    if (G_060A48C2 == 2) {
        FUN_0601aad2();
    }
}
