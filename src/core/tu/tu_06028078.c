/* Translation unit tu_06028078 (0x06028078..0x0602835C, 740 bytes) */
#include "sh2.h"

extern void FUN_06026ffc(s32 a, u32 b);
extern void FUN_06026eca(u32 a, u32 b);
extern void FUN_06027210(s32 a);
extern void FUN_0602798a(s32 a);
extern void FUN_060274f6(s32 a, u32 b);
extern void FUN_06027754(s32 a, u32 b);
extern void FUN_0602792a(u32 a);
extern void FUN_06006938(u32 a);
extern s32  FUN_060b1bbc(s32 val);

typedef struct {
    s32 dx;
    s32 dy;
    u16 dir;
} MoveDir;

typedef struct {
    s32 x;
    s32 y;
    s32 w;
    s32 h;
} Rect32;

typedef struct {
    u16 x;
    u16 y;
} Point16;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

typedef struct {
    u32 f00;
    u32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
} Zone24;

typedef struct {
    u8      pad0[16];
    Zone24 *zones;
    u8      pad1[32];
} StageInfo52;

#define G_MOVEDIR_CCB4 ((MoveDir *)0x0609CCB4)
#define G_SCALE_CCB2   (*(u16 *)0x0609CCB2)
#define G_STATE_PTR    (*(u8 **)0x060A481C)
#define G_BASE_1748    (*(u32 *)0x060A1748)
#define G_HANDLE_1744  (*(s32 *)0x060A1744)
#define G_HANDLE_174C  (*(u16 *)0x060A174C)
#define G_BLK_C0E0     ((u32 *)0x0609C0E0)
#define G_STAGE_IDX    (*(s16 *)0x060BFBCC)
#define G_STAGE_TBL    ((StageInfo52 *)0x06068B0C)

Point16 FUN_06028120(Rect32 *in);

/* ROM 0x06028078 */
// @func 0x06028078 DECOMPILED
void FUN_06028078(s16 mode)
{
    switch (mode) {
    case 0:
        G_MOVEDIR_CCB4->dir = 1;
        G_MOVEDIR_CCB4->dx = 0;
        G_MOVEDIR_CCB4->dy = 0x00010000;
        break;
    case 1:
        G_MOVEDIR_CCB4->dir = 0;
        G_MOVEDIR_CCB4->dx = 0;
        G_MOVEDIR_CCB4->dy = -0x00010000;
        break;
    case 2:
        G_MOVEDIR_CCB4->dir = 3;
        G_MOVEDIR_CCB4->dx = -0x00010000;
        G_MOVEDIR_CCB4->dy = 0;
        break;
    case 3:
        G_MOVEDIR_CCB4->dir = 2;
        G_MOVEDIR_CCB4->dx = 0x00010000;
        G_MOVEDIR_CCB4->dy = 0;
        break;
    case 4:
        G_MOVEDIR_CCB4->dir = 7;
        G_MOVEDIR_CCB4->dx = 0x00010000;
        G_MOVEDIR_CCB4->dy = 0x00010000;
        break;
    case 5:
        G_MOVEDIR_CCB4->dir = 6;
        G_MOVEDIR_CCB4->dx = 0x00010000;
        G_MOVEDIR_CCB4->dy = -0x00010000;
        break;
    case 6:
        G_MOVEDIR_CCB4->dir = 5;
        G_MOVEDIR_CCB4->dx = -0x00010000;
        G_MOVEDIR_CCB4->dy = 0x00010000;
        break;
    case 7:
        G_MOVEDIR_CCB4->dir = 4;
        G_MOVEDIR_CCB4->dx = -0x00010000;
        G_MOVEDIR_CCB4->dy = -0x00010000;
        break;
    case 8:
        G_MOVEDIR_CCB4->dir = G_STATE_PTR[24];
        G_MOVEDIR_CCB4->dx = 0;
        G_MOVEDIR_CCB4->dy = 0;
        break;
    }
}

/* ROM 0x06028120 */
// @func 0x06028120 DECOMPILED
Point16 FUN_06028120(Rect32 *in)
{
    Point16 pt;

    pt.x = (u16)((in->x + in->w / 2) / (s32)G_SCALE_CCB2);
    pt.y = (u16)((in->y + in->h / 2) / (s32)G_SCALE_CCB2);
    return pt;
}

/* ROM 0x0602816A */
// @func 0x0602816A DECOMPILED
s32 FUN_0602816a(Rect16 *rect, Rect32 *in)
{
    Point16 pt;
    s16 x, y, x2, y2;

    pt = FUN_06028120(in);
    x = rect->x;
    y = rect->y;
    x2 = (s16)(x + rect->w);
    y2 = (s16)(y + rect->h);

    if (pt.x >= x && pt.x < x2 && pt.y >= y && pt.y < y2) {
        return 1;
    }
    return 0;
}

/* ROM 0x060281C6 */
// @func 0x060281C6 DECOMPILED
void FUN_060281c6(void)
{
    FUN_06026ffc(4, G_BASE_1748);
    FUN_06027210(4);
    FUN_0602798a(4);

    if (G_BLK_C0E0[9] != 0) {
        FUN_06026eca(G_BASE_1748, G_BLK_C0E0[8] + 16);
        FUN_060274f6(4, G_BASE_1748);
    }
    if (G_BLK_C0E0[13] != 0) {
        FUN_06026eca(G_BASE_1748, G_BLK_C0E0[12] + 16);
        FUN_06027754(4, G_BASE_1748);
    }
    if (G_BLK_C0E0[17] != 0) {
        FUN_06026eca(G_BASE_1748, G_BLK_C0E0[16] + 16);
        FUN_0602792a(G_BASE_1748);
    }

    G_HANDLE_174C = (u16)G_HANDLE_1744;
    if (G_HANDLE_1744 != -1) {
        FUN_06006938(G_BASE_1748);
    }
    G_HANDLE_1744 = -1;
}

/* ROM 0x06028244 */
// @func 0x06028244 DECOMPILED
s16 FUN_06028244(s32 x, s32 y)
{
    s16 i;

    for (i = 0; G_STAGE_TBL[G_STAGE_IDX].zones[i].f00 != 0; i++) {
        s32 x0 = FUN_060b1bbc(G_STAGE_TBL[G_STAGE_IDX].zones[i].f08);
        s32 y0 = FUN_060b1bbc(G_STAGE_TBL[G_STAGE_IDX].zones[i].f0c);
        s32 x1 = x0 + FUN_060b1bbc(G_STAGE_TBL[G_STAGE_IDX].zones[i].f10);
        s32 y1 = y0 + FUN_060b1bbc(G_STAGE_TBL[G_STAGE_IDX].zones[i].f14);

        if (x >= x0 && y >= y0 && x < x1 && y < y1) {
            return i;
        }
    }
    return 0;
}
