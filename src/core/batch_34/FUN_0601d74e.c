/* ROM 0x0601D74E */
// @func 0x0601D74E DECOMPILED
#include "sh2.h"

/* Clears the 63-entry active pointer table at 0x0609AC60 and repopulates it
 * from the 24-byte-stride record list indexed by (*(s16 *)0x060BFBCC) in
 * 0x0605E07C, filtering records whose midpoint matches (*(s16 *)0x060A1478). */
extern s32 FUN_06009412(s32 x, s32 y);

#define G_TABLE_0609AC60 ((u8 **)0x0609AC60)
#define G_COUNT_0609AD60 (*(volatile s16 *)0x0609AD60)
#define G_LISTS_0605E07C ((u8 **)0x0605E07C)
#define G_IDX_060BFBCC   (*(volatile s16 *)0x060BFBCC)
#define G_AREA_060A1478  (*(volatile s16 *)0x060A1478)

void FUN_0601d74e(void)
{
    u8 **p;
    u8 **end;
    u8  *entry;
    s16  x0;
    s32  cx;
    s32  cy;
    s16  cnt;

    p = G_TABLE_0609AC60;
    end = G_TABLE_0609AC60 + 63;
    while (p < end) {
        *p++ = (u8 *)0;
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
