/* Translation unit tu_0601d746 (0x0601D746..0x0601D930, 490 bytes) */
#include "sh2.h"

extern s32 FUN_06009412(s32 x, s32 y);
extern u32 FUN_06006830(u8 *v);
extern u32 FUN_06006da8(u32 a, u32 b, u32 c, u32 d);
extern void FUN_06005b24(void);
extern void FUN_06006952(u32 a, u32 b, u32 c);
extern void FUN_06006036(void);
extern void FUN_06006938(u32 a);

#define G_0609AC5C       (*(u32 *)0x0609AC5C)
#define G_TABLE_0609AC60 ((u8 **)0x0609AC60)
#define G_COUNT_0609AD60 (*(s16 *)0x0609AD60)
#define G_0609AD64       (*(u32 *)0x0609AD64)
#define G_LISTS_0605E07C ((u8 **)0x0605E07C)
#define G_IDX_060BFBCC   (*(s16 *)0x060BFBCC)
#define G_AREA_060A1478  (*(s16 *)0x060A1478)
#define G_0605E1C4       ((s8 *)0x0605E1C4)
#define G_060A7840       ((s8 *)0x060A7840)

/* ROM 0x0601D746 */
// @func 0x0601D746 DECOMPILED
void FUN_0601d746(void)
{
    G_0609AC5C = 0x00263800u;
}

/* ROM 0x0601D74E */
// @func 0x0601D74E DECOMPILED
void FUN_0601d74e(void)
{
    s32  i;
    u8  *entry;
    s16  x0;
    s32  cx;
    s32  cy;
    s16  cnt;

    for (i = 0; i < 63; i++) {
        G_TABLE_0609AC60[i] = (u8 *)0;
    }

    entry = G_LISTS_0605E07C[G_IDX_060BFBCC];
    if (entry == (u8 *)0) {
        return;
    }

    G_COUNT_0609AD60 = 0;

    while (*(s16 *)(entry + 0) != -1 || *(s16 *)(entry + 2) != -1) {
        x0 = *(s16 *)(entry + 10);
        if (x0 != -1) {
            cy = ((s32)*(s16 *)(entry + 12) + (s32)*(s16 *)(entry + 16)) / 2;
            cx = ((s32)x0 + (s32)*(s16 *)(entry + 14)) / 2;
            if (FUN_06009412(cx, cy) != (s32)G_AREA_060A1478) {
                if (G_COUNT_0609AD60 >= 63) {
                    break;
                }
                entry += 24;
                continue;
            }
        }

        cnt = G_COUNT_0609AD60;
        G_COUNT_0609AD60 = (s16)(cnt + 1);
        G_TABLE_0609AC60[cnt] = entry;
        *(u8 *)(entry + 19) = 0;

        if (G_COUNT_0609AD60 >= 63) {
            break;
        }
        entry += 24;
    }
}

/* ROM 0x0601D83C */
// @func 0x0601D83C DECOMPILED
u8 *FUN_0601d83c(s16 v)
{
    s8 *g = G_0605E1C4;
    s8 *t = G_060A7840;

    g[2] = t[v / 0x100];
    g[3] = t[(v / 16) % 16];
    g[4] = t[(v % 0x100) % 16];
    return (u8 *)g;
}

/* ROM 0x0601D896 */
// @func 0x0601D896 DECOMPILED
void FUN_0601d896(s16 id)
{
    u32 handle;

    if (id == -1) {
        return;
    }

    G_0609AD64 = FUN_06006830(FUN_0601d83c(id));
    handle = FUN_06006da8(G_0609AD64, 0, 0, 0);

    FUN_06005b24();
    FUN_06005b24();

    FUN_06006952(G_0609AD64, G_0609AC5C, handle);
    FUN_06006036();

    FUN_06006938(G_0609AD64);
}
