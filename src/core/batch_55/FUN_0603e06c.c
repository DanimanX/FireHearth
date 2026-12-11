/* ROM 0x0603E06C */
// @func 0x0603E06C DECOMPILED
#include "sh2.h"

extern s32 FUN_0601dbae(s32 flag_id);
extern void FUN_0601db64(s32 flag_id);

/* Updates 7 per-category flag counts at 0x060BFC42..0x060BFC48 from a 7x8
 * table of flag IDs at 0x060A94DC, sets milestone flags 989..996 when all 7
 * categories exceed thresholds 0..7 respectively, and updates status bytes in
 * the array at 0x060BFC34 based on event flags 1110..1118 and 351..354. */
typedef struct {
    s16 data[7][8];
} FlagTable;

void FUN_0603e06c(void)
{
    FlagTable table;
    u8 *counts;
    u8 *flags;
    s32 i;
    s32 j;
    s32 sum;

    table = *(const FlagTable *)0x060A94DC;

    counts = (u8 *)0x060BFC42;
    for (i = 0; i < 7; i++) {
        sum = 0;
        for (j = 0; j < 8; j++) {
            sum += FUN_0601dbae((s32)table.data[i][j]);
            counts[i] = (u8)sum;
        }
    }

    if ((s32)counts[0] > 0 && (s32)counts[1] > 0 &&
        (s32)counts[2] > 0 && (s32)counts[3] > 0 &&
        (s32)counts[4] > 0 && (s32)counts[5] > 0 &&
        (s32)counts[6] > 0) {
        FUN_0601db64(989);
    }
    if ((s32)counts[0] > 1 && (s32)counts[1] > 1 &&
        (s32)counts[2] > 1 && (s32)counts[3] > 1 &&
        (s32)counts[4] > 1 && (s32)counts[5] > 1 &&
        (s32)counts[6] > 1) {
        FUN_0601db64(990);
    }
    if ((s32)counts[0] > 2 && (s32)counts[1] > 2 &&
        (s32)counts[2] > 2 && (s32)counts[3] > 2 &&
        (s32)counts[4] > 2 && (s32)counts[5] > 2 &&
        (s32)counts[6] > 2) {
        FUN_0601db64(991);
    }
    if ((s32)counts[0] > 3 && (s32)counts[1] > 3 &&
        (s32)counts[2] > 3 && (s32)counts[3] > 3 &&
        (s32)counts[4] > 3 && (s32)counts[5] > 3 &&
        (s32)counts[6] > 3) {
        FUN_0601db64(992);
    }
    if ((s32)counts[0] > 4 && (s32)counts[1] > 4 &&
        (s32)counts[2] > 4 && (s32)counts[3] > 4 &&
        (s32)counts[4] > 4 && (s32)counts[5] > 4 &&
        (s32)counts[6] > 4) {
        FUN_0601db64(993);
    }
    if ((s32)counts[0] > 5 && (s32)counts[1] > 5 &&
        (s32)counts[2] > 5 && (s32)counts[3] > 5 &&
        (s32)counts[4] > 5 && (s32)counts[5] > 5 &&
        (s32)counts[6] > 5) {
        FUN_0601db64(994);
    }
    if ((s32)counts[0] > 6 && (s32)counts[1] > 6 &&
        (s32)counts[2] > 6 && (s32)counts[3] > 6 &&
        (s32)counts[4] > 6 && (s32)counts[5] > 6 &&
        (s32)counts[6] > 6) {
        FUN_0601db64(995);
    }
    if ((s32)counts[0] > 7 && (s32)counts[1] > 7 &&
        (s32)counts[2] > 7 && (s32)counts[3] > 7 &&
        (s32)counts[4] > 7 && (s32)counts[5] > 7 &&
        (s32)counts[6] > 7) {
        FUN_0601db64(996);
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
