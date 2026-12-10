/* ROM 0x0603E06C */
// @func 0x0603E06C DECOMPILED
#include "sh2.h"

extern s32 FUN_0601dbae(s32 flag_id);
extern void FUN_0601db64(s32 flag_id);

/* Updates 7 per-category flag counts at 0x060BFC42..0x060BFC48 from a 7x8
 * table of flag IDs at 0x060A94DC, sets milestone flags 989..996 when all 7
 * categories exceed thresholds 0..7 respectively, and updates status bytes in
 * the array at 0x060BFC34 based on event flags 1110..1118 and 351..354. */
void FUN_0603e06c(void)
{
    s16 table[7][8];
    const s16 *src;
    s16 *dst;
    u8 *counts;
    u8 *flags;
    s32 i;
    s32 j;
    s32 sum;

    src = (const s16 *)0x060A94DC;
    dst = &table[0][0];
    for (i = 0; i < 56; i++) {
        dst[i] = src[i];
    }

    counts = (u8 *)0x060BFC42;
    for (i = 0; i < 7; i++) {
        sum = 0;
        for (j = 0; j < 8; j++) {
            sum += FUN_0601dbae((s32)table[i][j]);
            counts[i] = (u8)sum;
        }
    }

    for (i = 0; i < 8; i++) {
        if ((s32)counts[0] > i && (s32)counts[1] > i &&
            (s32)counts[2] > i && (s32)counts[3] > i &&
            (s32)counts[4] > i && (s32)counts[5] > i &&
            (s32)counts[6] > i) {
            FUN_0601db64(989 + i);
        }
    }

    flags = (u8 *)0x060BFC34;

    if (FUN_0601dbae(1110) == 1) {
        flags[4] = 1;
    }
    if (FUN_0601dbae(1110) == 1 && FUN_0601dbae(351) == 1) {
        flags[4] = 0;
    }

    if (FUN_0601dbae(1111) == 1) {
        flags[4] = 2;
    }
    if (FUN_0601dbae(1111) == 1 && FUN_0601dbae(352) == 1) {
        flags[4] = 0;
    }

    if (FUN_0601dbae(1112) == 1) {
        flags[4] = 3;
    }
    if (FUN_0601dbae(1112) == 1 && FUN_0601dbae(353) == 1) {
        flags[4] = 0;
    }

    if (FUN_0601dbae(1113) == 1) {
        flags[4] = 4;
    }
    if (FUN_0601dbae(1113) == 1 && FUN_0601dbae(354) == 1) {
        flags[4] = 0;
    }

    if (FUN_0601dbae(1114) == 1 && flags[12] == 0) {
        flags[12] = 1;
    }
    if (FUN_0601dbae(1115) == 1 && flags[13] == 0) {
        flags[13] = 1;
    }
    if (FUN_0601dbae(1116) == 1 && flags[11] == 0) {
        flags[11] = 1;
    }
    if (FUN_0601dbae(1117) == 1 && flags[6] == 0) {
        flags[6] = 1;
    }
    if (FUN_0601dbae(1118) == 1 && flags[5] == 0) {
        flags[5] = 1;
    }
}
