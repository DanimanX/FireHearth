/* ROM 0x0603B850 */
// @func 0x0603B850 DECOMPILED
#include "sh2.h"

#define G_060A93C4 (*(u32 *)0x060A93C4)
#define G_060A93C8 (*(u32 *)0x060A93C8)
#define G_0603B8F8 (*(u16 *)0x0603B8F8)

extern void FUN_0603bdbc(u32 *param1, u32 *param2, u32 *param3, u16 param4, u16 param5, u16 param6);
extern void FUN_0603d6d8(u32 *param1, u32 *param2, u32 *param3, u16 param4, u16 param5, u16 param6);

void FUN_0603b850(u16 item_index)
{
    u32 local_buf[6];
    u32 *table_base;
    u32 *element_ptr;
    u32 *next_element_ptr;
    u16 element_value;
    u16 element_offset;

    local_buf[1] = item_index;

    table_base = (u32 *)0x060A93C4;
    local_buf[3] = table_base[0];
    local_buf[4] = table_base[1];
    local_buf[5] = 0;

    element_ptr = &local_buf[3];
    element_value = local_buf[1];
    element_offset = element_value * 4;
    element_ptr = element_ptr + element_offset;

    local_buf[0] = (u32)element_ptr;
    next_element_ptr = element_ptr + 2;
    local_buf[2] = (u32)next_element_ptr;
    element_value = (u16)*next_element_ptr;

    FUN_0603bdbc(element_ptr, (u32 *)&element_value, next_element_ptr, (u16)(*element_ptr >> 16), 0, 26);

    element_ptr = &local_buf[3];
    element_value = local_buf[1];
    element_offset = element_value * 4;
    element_ptr = element_ptr + element_offset;

    local_buf[0] = (u32)element_ptr;
    next_element_ptr = (u32 *)local_buf[2];
    element_value = (u16)*next_element_ptr;

    FUN_0603d6d8(element_ptr, (u32 *)&element_value, next_element_ptr, (u16)(*element_ptr >> 16), 0, G_0603B8F8);
}
