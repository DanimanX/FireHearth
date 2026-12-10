/* ROM 0x0602BC70 */
// @func 0x0602BC70 DECOMPILED
#include "sh2.h"

extern u32 FUN_06006a50(u32);
extern u32 FUN_060b4814(u32);
extern u32 FUN_06006e04(u32, u32, u32, u32);
extern u32 FUN_060b4bb6(u32, u32, u32, u32, u32, u32);
extern u32 FUN_060b28d0(u32 *);
extern u32 FUN_060b2b30(u32);
extern u32 FUN_0602c97c(u32);
extern u32 FUN_0602c346(u32);
extern u32 FUN_060b2b9e(u32);

#define G_002B1800 (*(u32 *)0x002B1800)
#define G_060A6CE8 (*(u32 *)0x060A6CE8)
#define G_0607AF8C (*(u8  *)0x0607AF8C)
#define G_060A7DE4 (*(u32 *)0x060A7DE4)
#define G_060A7DF0 (*(u32 *)0x060A7DF0)
#define G_0606B8A4 (*(u32 *)0x0606B8A4)
#define G_060A4908 (*(u32 *)0x060A4908)
#define G_25A00404 (*(u32 *)0x25A00404)
#define G_25A00080 (*(u32 *)0x25A00080)
#define G_060A490C (*(u32 *)0x060A490C)
#define G_25A000A0 (*(u32 *)0x25A000A0)
#define G_25A00000 (*(u32 *)0x25A00000)
#define G_25A00400 (*(u32 *)0x25A00400)
#define G_060A4910 (*(u32 *)0x060A4910)
#define G_25A00408 (*(u32 *)0x25A00408)
#define G_060A4914 (*(u32 *)0x060A4914)

void FUN_0602bc70(void)
{
    u32 low_work_ram;
    u32 high_work_ram;
    u8 *slot_counter;
    u32 slot_index;
    u32 result;
    u32 saved_result;
    u32 param_count;
    u32 param_base;
    u32 param_value;
    u32 temp;
    volatile u32 base_addr;
    u32 *stack_frame;

    low_work_ram = 0x002B1800;
    high_work_ram = 0x060A6CE8;
    slot_counter = (u8 *)0x0607AF8C;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    FUN_06006a50(slot_index << 2);
    *(u32 *)(high_work_ram + (slot_index << 2)) = 0x0003005E;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = 0x00030064;
    result = FUN_060b4814(slot_index << 2);
    *(u32 *)(high_work_ram + (slot_index << 2)) = result;

    if (result >= 0) {
        saved_result = result;
    } else {
        saved_result = 0;
        FUN_06006e04(G_060A7DE4, G_060A7DF0, 0, 0);
    }

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    param_count = G_002B1800;
    param_base = 0;
    param_value = 0;
    *(u32 *)(high_work_ram + (slot_index << 2)) = 0x00030069;

    do {
        result = FUN_060b4bb6(saved_result, param_base, param_value, 0, param_count, low_work_ram);
        param_value = result;
    } while ((s32)result >= 0);

    saved_result = result;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    param_base = 0x00030074;
    *(u32 *)(high_work_ram + (slot_index << 2)) = param_base;
    param_base += 2;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = param_base;
    param_base += 2;

    stack_frame = (u32 *)0x060A4908;
    *(u32 *)stack_frame = low_work_ram;
    *(u32 *)(stack_frame + 1) = saved_result;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = param_base;
    param_base += 2;

    *(u32 *)(stack_frame + 2) = G_0606B8A4;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = param_base;
    param_base += 2;

    *(u32 *)(stack_frame + 3) = param_count;
    param_base += 6;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = param_base;

    FUN_060b28d0(stack_frame);

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = 0x00030082;

    FUN_060b2b30(15);

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = 0x00030084;

    temp = G_25A00404;
    G_060A4908 = G_25A00080 + *(u32 *)temp;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = 0x00030087;

    temp = G_25A000A0;
    G_060A490C = temp + *(u32 *)G_25A00404;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = 0x00030089;

    temp = G_25A00000 + 8;
    temp = *(u32 *)(G_25A00400 + temp);
    temp = temp + G_25A00000;
    G_060A4910 = *(u8 *)temp;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = 0x0003008B;

    temp = G_25A00408;
    G_060A4914 = G_25A00408 + *(u32 *)temp + G_25A00000;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = 0x0003008D;

    temp = FUN_0602c97c(0);

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = 0x00030092;

    temp = FUN_0602c346(0);

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = 0x00030096;

    if (temp != 0) {
        do {
            G_0607AF8C = G_0607AF8C + 1;
            slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
            *(u32 *)(high_work_ram + (slot_index << 2)) = 0x00030098;
        } while (1);
    }

    base_addr = temp;
    *(u32 *)(base_addr + 4)  = *(u32 *)(base_addr + 4)  | 0x80000000;
    *(u32 *)(base_addr + 12) = *(u32 *)(base_addr + 12) | 0x80000000;
    *(u32 *)(base_addr + 20) = *(u32 *)(base_addr + 20) | 0x80000000;
    *(u32 *)(base_addr + 28) = *(u32 *)(base_addr + 28) | 0x80000000;

    G_0607AF8C = G_0607AF8C + 1;
    slot_index = (u32)(G_0607AF8C - 1) & 0xFF;
    *(u32 *)(high_work_ram + (slot_index << 2)) = 0x0003009E;

    FUN_060b2b9e(0);
}
