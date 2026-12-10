/* ROM 0x060082B4 */
// @func 0x060082B4 DECOMPILED
#include "sh2.h"

#define G_06008300 (*(u32 *)0x06008300)
#define G_060083CE (*(u16 *)0x060083CE)
#define G_060083D0 (*(u32 *)0x060083D0)
#define G_06008458 (*(u16 *)0x06008458)
#define G_0600845A (*(u16 *)0x0600845A)
#define G_0600845C (*(u16 *)0x0600845C)
#define G_0600845E (*(u16 *)0x0600845E)
#define G_06008460 (*(u16 *)0x06008460)
#define G_06008462 (*(u16 *)0x06008462)
#define G_06008464 (*(u16 *)0x06008464)
#define G_06008466 (*(u16 *)0x06008466)
#define G_06008468 (*(u16 *)0x06008468)
#define G_0600846A (*(u16 *)0x0600846A)
#define G_0600846C (*(u16 *)0x0600846C)
#define G_0600846E (*(u16 *)0x0600846E)
#define G_06008470 (*(u32 *)0x06008470)

extern u32 FUN_0600b0a8(u32, u32, u32, u32);

u32 FUN_060082b4(u32 param1, u32 param2)
{
    u32 high_work_ram;
    u32 struct_a;
    u32 struct_b;
    u32 field_20;
    u32 flag;
    u32 val;
    u32 result;
    u32 temp;

    high_work_ram = G_06008300;
    struct_a = (s8)((param1 * 4 + param1) * 4);
    struct_a = high_work_ram + struct_a;
    struct_a = *(u32 *)(struct_a + 4);
    struct_a = *(u32 *)(struct_a + 4);
    struct_b = (s8)((param2 * 4 + param2) * 4);
    struct_b = high_work_ram + struct_b;

    flag = 0;
    val = 4;
    temp = 7;

    if ((*(u32 *)(struct_a + 100) != 0) || (*(u32 *)(struct_a + 104) != 0))
        goto check_next_a;

    if ((*(u32 *)(struct_a + 108) == 0) || (*(u32 *)(struct_a + 112) != 0))
        goto check_next_a;

    if (flag != 0)
    {
        if ((*(u16 *)(struct_a + 92) == 1) && (*(u32 *)(struct_a + 36) >= G_060083D0))
            goto check_next_a;
    }

    result = (u16)(*(u16 *)(G_060083CE + struct_a));
    if ((result & flag) == 0)
        goto check_next_a;
    if ((flag & flag) == 0)
        goto check_next_a;
    if ((val & result) != 0)
        goto check_next_a;

    temp = *(u32 **)(*(u32 *)(*(u32 *)(struct_b + 4) + 4) + 4);

    if ((*(u32 *)(temp + 100) != 0) || (*(u32 *)(temp + 104) != 0))
        goto check_next_a;
    if ((*(u32 *)(temp + 108) == 0) || (*(u32 *)(temp + 112) != 0))
        goto check_next_a;

    result = (u16)(*(u16 *)(G_060083CE + temp));
    if ((result & flag) == 0)
        goto check_next_a;
    if ((flag & flag) == 0)
        goto check_next_a;
    if ((val & result) != 0)
        goto check_next_a;

    result = FUN_0600b0a8(struct_a + 20, struct_b + 20, temp, 0);
    if (result == 0)
        goto check_next_a;

    field_20 = (u16)(*(u16 *)(struct_a + 20));
    if ((temp & (u32)(*(u16 *)(struct_a + 92))) == 0)
        goto store_result;

    if (field_20 == 0)
    {
        *(u8 *)(temp + 97) = (u8)flag;
    }
    else if (field_20 == 1)
    {
        *(u8 *)(temp + 97) = (u8)flag;
    }
    else if (field_20 == 2 || field_20 == 100)
    {
        *(u8 *)(temp + 97) = 2;
    }
    else if (field_20 == G_06008458 || field_20 == G_0600845A ||
             field_20 == G_0600845C || field_20 == G_0600845E)
    {
        *(u8 *)(temp + 97) = (u8)flag;
    }
    else if (field_20 == G_06008460 || field_20 == G_06008462 ||
             field_20 == G_06008464 || field_20 == G_06008466)
    {
        *(u8 *)(temp + 97) = (u8)flag;
    }
    else if (field_20 == G_06008468 || field_20 == G_0600846A ||
             field_20 == G_0600846C || field_20 == G_0600846E)
    {
        *(u8 *)(temp + 97) = 2;
    }

store_result:
    *(u32 *)(temp + 116) = struct_a;
    *(u32 *)(struct_a + 108) = temp;
    *(u32 *)(temp + 112) = struct_a;

check_next_a:
    temp = *(u32 *)(*(u32 *)(*(u32 *)(struct_b + 4) + 4) + 4);
    result = (s8)((*(u8 *)(temp + 15) * 4 + *(u8 *)(temp + 15)) * 4);
    result = high_work_ram + result;

    return result;
}
