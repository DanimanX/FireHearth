/* ROM 0x060BD240 */
// @func 0x060BD240 DECOMPILED
#include "sh2.h"

#define HIGH_WORK_RAM (*(u32 *)0x060C47F8)
#define BIOS_FFFF     ((u32)0x0000FFFF)
#define BIOS_FFF7     ((u32)0x0000FFF7)

extern void FUN_060be4b8(void);
extern void FUN_060bd8ba(void);
extern void FUN_060bd810(void);
extern void FUN_060bdf14(void);
extern void FUN_060b7814(void);

void FUN_060bd240(u32 *param)
{
    u32 *work_base;
    u32 *counter_ptr;
    u32 counter_value;
    u32 field_offset;
    u32 field_value;
    u32 result;
    u32 status = 0;
    u32 temp;
    u32 arg;

    work_base = (u32 *)HIGH_WORK_RAM;

    field_offset = 0x0338;
    field_value = *(u32 *)((u8 *)work_base + field_offset);
    if (field_value == 1) {
        status = 1;
        goto check_state;
    }

    field_offset = 0x0340;
    field_value = *(u32 *)((u8 *)work_base + field_offset);
    if (field_value != 0) {
        field_offset = 0x033C;
        field_value = *(u32 *)((u8 *)work_base + field_offset);
        if (field_value == BIOS_FFFF) {
            field_offset = 0x033E;
            arg = *(u32 *)((u8 *)work_base + field_offset);
            FUN_060be4b8();
            result = 0;
            if (result != 0) {
                status = 1;
                goto return_result;
            }
            FUN_060bd8ba();
            counter_ptr = (u32 *)param;
            counter_value = *counter_ptr;
            counter_value = counter_value + 1;
            *counter_ptr = counter_value;
            field_offset = 0x0338;
            *(u32 *)((u8 *)work_base + field_offset) = 4;
            goto check_state;
        }
    }

    field_offset = 0x033C;
    field_value = *(u32 *)((u8 *)work_base + field_offset);
    if (field_value != 0) {
        status = 0;
        goto check_state;
    }

    status = 0;
    goto check_state;

check_state:
    field_offset = 0x0356;
    field_value = *(u32 *)((u8 *)work_base + field_offset);
    if (field_value == 2) {
        field_offset = 0x0358;
        temp = *(u32 *)((u8 *)work_base + field_offset);
        field_offset = 0x0358;
        arg = *(u32 *)((u8 *)work_base + field_offset);
        arg = arg - 4;
        field_offset = 0x0358;
        arg = *(u32 *)((u8 *)work_base + field_offset);
        arg = arg - 4;
        field_offset = 0x0358;
        temp = *(u32 *)((u8 *)work_base + field_offset);
        temp = temp - 4;
        FUN_060bdf14();
        result = 0;
        counter_ptr = (u32 *)param;
        counter_value = *counter_ptr;
        counter_value = counter_value + 1;
        *counter_ptr = counter_value;
        if (result == 0) {
            field_offset = 0x0356;
            *(u32 *)((u8 *)work_base + field_offset) = 3;
            FUN_060bd8ba();
        }
    }

    field_offset = 0x0356;
    field_value = *(u32 *)((u8 *)work_base + field_offset);
    if (field_value == 3) {
        arg = 0x035A;
        FUN_060bd810();
        result = 0;
        if (result != 0) {
            status = 0;
        }
    }

    field_offset = 0x0356;
    field_value = *(u32 *)((u8 *)work_base + field_offset);
    if (field_value == 4) {
        arg = 64;
        FUN_060bd810();
        result = 0;
        if (result != 0) {
            status = 0;
        }
    }

    if (status == 1) {
        status = 1;
        goto return_result;
    }

    arg = BIOS_FFF7;
    FUN_060b7814();

return_result:
    result = status;
}
