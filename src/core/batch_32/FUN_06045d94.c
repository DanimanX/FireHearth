/* ROM 0x06045D94 */
// @func 0x06045D94 DECOMPILED
#include "sh2.h"

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Vec3_06045d94;

typedef struct {
    u8 pad0[20];
    u32 field_14;
    u8 field_18;
    u8 pad19[3];
    Vec3_06045d94 pos;
    u8 pad28[196];
    s32 field_ec;
    s32 field_f0;
} Obj_06045d94;

extern void FUN_0600c484(Obj_06045d94 *, s32, s32);
extern void FUN_0600b3e0(u32 *);
extern s32 FUN_0600c560(Obj_06045d94 *);

#define HIGH_WORK_RAM ((s16 *)0x06058150)

s32 FUN_06045d94(Obj_06045d94 *obj, u8 flag)
{
    Vec3_06045d94 saved_fields;
    Vec3_06045d94 backup_fields;
    s32 table_entry;
    s32 result;

    table_entry = HIGH_WORK_RAM[flag];

    saved_fields = obj->pos;

    FUN_0600c484(obj, table_entry, obj->field_ec << 16);
    FUN_0600b3e0(&obj->field_14);

    if ((s8)FUN_0600c560(obj) == 0) {
        backup_fields = obj->pos;

        if (obj->field_f0 == 0) {
            table_entry += 16384;
        } else {
            table_entry -= 16384;
        }

        FUN_0600c484(obj, table_entry, obj->field_ec << 16);
        FUN_0600b3e0(&obj->field_14);

        if ((s8)FUN_0600c560(obj) == 0) {
            obj->pos = saved_fields;
            result = 1;
        } else {
            obj->field_18 = flag;
            obj->pos = backup_fields;
            result = 0;
        }
    } else {
        result = 1;
        obj->pos = saved_fields;
    }

    return result;
}
