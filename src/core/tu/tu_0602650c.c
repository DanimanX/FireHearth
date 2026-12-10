/* Translation unit tu_0602650c (0x0602650C..0x06026614, 264 bytes) */
#include "sh2.h"

extern s32 FUN_0601dbae(s32 flag);
extern void FUN_0602bf8e(s32 bgm);
extern void scsp_cmd_dispatch(s32 mode, s32 arg1);

typedef struct {
    s8 v[82];
} Table2650c;

typedef struct {
    s16 stage;
    u8 pad[8];
    u8 name[8];
} StageInfo2650c;

/* @func 0x0602650C DECOMPILED */
void FUN_0602650c(void)
{
    Table2650c table;
    s16 stage;
    s32 bgm;
    s32 mode;

    table = *(const Table2650c *)0x060A7CD0;
    stage = *(s16 *)0x060BFBCC;
    bgm = table.v[stage];
    mode = 1;

    if (stage == 63) {
        if (FUN_0601dbae(0x0100) != 0) {
            bgm = 13;
        } else if (FUN_0601dbae(0x0103) != 0) {
            bgm = 12;
        }
    } else if (stage == 11) {
        if (FUN_0601dbae(0x00F4) == 1 && FUN_0601dbae(0x00F7) == 0) {
            bgm = 39;
        }
    } else if (stage == 68) {
        mode = 2;
    } else if (stage == 41) {
        if (FUN_0601dbae(0x015A) != 0) {
            bgm = 45;
        }
    }

    FUN_0602bf8e(bgm);
    scsp_cmd_dispatch(mode, 0);
}

/* @func 0x060265AA DECOMPILED */
void FUN_060265aa(void)
{
    StageInfo2650c *info = (StageInfo2650c *)0x060BFBCC;

    info->name[0] = 'S';
    info->name[1] = 'T';
    info->name[2] = 'A';
    info->name[3] = 'G';
    info->name[4] = 'E';
    info->name[5] = info->stage / 10 + '0';
    info->name[6] = info->stage % 10 + '0';
    info->name[7] = '\0';
}
