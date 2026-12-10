/* ROM 0x06045D94 */
// @func 0x06045D94 DECOMPILED
#include "sh2.h"

extern u32 FUN_0600c484(u32, u32, u32);
extern u32 FUN_0600b3e0(u32);
extern u32 FUN_0600c560(u32);

#define HIGH_WORK_RAM ((u32)0x06058150)
#define G_06045E64    (*(u16 *)0x06045E64)
#define G_06045E66    (*(u16 *)0x06045E66)
#define G_06045E68    (*(u16 *)0x06045E68)

s32 FUN_06045d94(u32 *obj, u8 flag, u32 field28, u32 field32, u32 field36)
{
    u32 *stack_base;
    u32 saved_fields[3];
    u32 backup_fields[3];
    u32 table_base;
    u32 table_index;
    u32 table_entry;
    u32 offset;
    u32 result;
    s32 call_result;

    stack_base = (u32 *)((u8 *)obj + 24);
    table_index = flag << 1;
    table_base = *(u32 *)(HIGH_WORK_RAM + table_index);
    table_entry = table_base;

    saved_fields[0] = field28;
    saved_fields[1] = field32;
    saved_fields[2] = field36;

    offset = *(u32 *)((u8 *)obj + G_06045E64);
    offset = offset << 16;

    call_result = FUN_0600c484((u32)obj, table_entry, offset);
    FUN_0600b3e0((u32)obj + 20);
    call_result = (s8)FUN_0600c560((u32)obj);

    if (call_result >= 0) {
        backup_fields[0] = field28;
        backup_fields[1] = field32;
        backup_fields[2] = field36;

        offset = *(u32 *)((u8 *)obj + G_06045E68);
        if (offset) {
            table_entry = table_entry - G_06045E66;
        }

        offset = *(u32 *)((u8 *)obj + G_06045E64);
        offset = offset << 16;

        call_result = FUN_0600c484((u32)obj, table_entry, offset);
        FUN_0600b3e0((u32)obj + 20);
        call_result = (s8)FUN_0600c560((u32)obj);

        if (call_result >= 0) {
            obj[7] = saved_fields[0];
            obj[8] = saved_fields[1];
            obj[9] = saved_fields[2];
            result = 1;
        } else {
            obj[6] = flag;
            obj[7] = backup_fields[0];
            obj[8] = backup_fields[1];
            obj[9] = backup_fields[2];
            result = 0;
        }
    } else {
        result = 1;
        obj[7] = saved_fields[0];
        obj[8] = saved_fields[1];
        obj[9] = saved_fields[2];
    }

    return result;
}
