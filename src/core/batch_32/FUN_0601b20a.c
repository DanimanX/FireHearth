/* ROM 0x0601B20A */
// @func 0x0601B20A DECOMPILED
#include "sh2.h"

extern void FUN_0601d0a6(void);
extern void FUN_0602c84c(void);

#define G_0601B350 (*(u32 *)0x0601B350)
#define G_0601B354 (*(u32 *)0x0601B354)
#define G_0601B358 (*(u32 *)0x0601B358)

s32 FUN_0601b20a(u8 *entity)
{
    s32 result;
    s32 field16;
    s32 field17;
    s32 field137;
    u8 *sub_struct;
    s32 field92;
    s32 field139;
    s32 field141;
    s32 field136;
    s32 field140;
    s32 field20;
    s32 field142;
    s32 field144;
    s32 field146;
    s32 field148;
    u8 *work_ram;
    s32 flag;
    s32 neg_value;
    s32 shift_val;

    field16 = entity[16];
    if (field16 < 0) {
        field17 = entity[17];
        if (field17 != 0) {
            goto check_field137;
        }
        result = -1;
        goto done;
    }
    goto check_field137;

check_field137:
    field137 = entity[137];
    if (field137 < 0) {
        result = 0;
        goto done;
    }

    sub_struct = *(u8 **)(entity + 112);
    if (sub_struct == 0) {
        result = 0;
        goto done;
    }

    field92 = *(u16 *)(sub_struct + 92);
    if (field92 == 0) {
        result = 0;
        goto done;
    }

    field139 = entity[139];
    field141 = entity[141];
    work_ram = (u8 *)G_0601B350;

    if (field139 != 0) {
        flag = 1;
    } else {
        flag = 0;
        entity[16] = 1;
        entity[17] = 1;
    }

    entity[136] = (u8)field139;
    neg_value = -(s32)field139;
    FUN_0601d0a6();

    field140 = entity[140];
    shift_val = (field140 << 5) + 20;
    FUN_0602c84c();

    work_ram[0] = 0;
    result = 1;
    goto done;

done:
    return result;
}
