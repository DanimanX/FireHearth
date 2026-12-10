/* ROM 0x06033488 */
// @func 0x06033488 DECOMPILED
#include "sh2.h"

extern void FUN_060afb14(u32 arg);
extern void FUN_060b0514(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7);
extern void FUN_060afbd8(void);
extern void FUN_060aeb48(void);

#define G_06074430 (*(u16 *)0x06074430)
#define G_0607AF8C (*(u8 *)0x0607AF8C)
#define G_060A6CE8 (*(u32 *)0x060A6CE8)
#define G_060A6CE8_0 (*(u32 *)0x060A6CE8)
#define G_060A6CE8_1 (*(u32 *)0x060A6CEC)
#define G_060A6CE8_2 (*(u32 *)0x060A6CF0)
#define G_060A6CE8_3 (*(u32 *)0x060A6CF4)
#define G_060A6CE8_4 (*(u32 *)0x060A6CF8)
#define G_060A6CE8_5 (*(u32 *)0x060A6CFC)
#define G_060A6CE8_6 (*(u32 *)0x060A6D00)
#define G_060A6CE8_7 (*(u32 *)0x060A6D04)
#define G_060A6CE8_8 (*(u32 *)0x060A6D08)
#define G_060A6CE8_9 (*(u32 *)0x060A6D0C)
#define G_060A6CE8_A (*(u32 *)0x060A6D10)
#define G_060A6CE8_B (*(u32 *)0x060A6D14)
#define G_060A6CE8_C (*(u32 *)0x060A6D18)
#define G_060A6CE8_D (*(u32 *)0x060A6D1C)
#define G_060A6CE8_E (*(u32 *)0x060A6D20)
#define G_060A6CE8_F (*(u32 *)0x060A6D24)
#define G_0603351C (*(u16 *)0x0603351C)
#define G_0603351E (*(u16 *)0x0603351E)
#define G_06033520 (*(u16 *)0x06033520)
#define G_06033522 (*(u16 *)0x06033522)

void FUN_06033488(u32 *param)
{
    u32 *table_base;
    u8 slot_index;
    u32 slot_value;
    u32 saved_param;
    u32 result = 0;
    u32 field_4;
    u32 field_6;

    G_06074430 = G_0603351C;

    table_base = (u32 *)G_060A6CE8;
    slot_index = G_0607AF8C;
    G_0607AF8C = slot_index + 1;
    slot_index = slot_index - 1;
    slot_value = 0x00020410;

    switch (slot_index) {
        case 0: G_060A6CE8_0 = slot_value; break;
        case 1: G_060A6CE8_1 = slot_value; break;
        case 2: G_060A6CE8_2 = slot_value; break;
        case 3: G_060A6CE8_3 = slot_value; break;
        case 4: G_060A6CE8_4 = slot_value; break;
        case 5: G_060A6CE8_5 = slot_value; break;
        case 6: G_060A6CE8_6 = slot_value; break;
        case 7: G_060A6CE8_7 = slot_value; break;
        case 8: G_060A6CE8_8 = slot_value; break;
        case 9: G_060A6CE8_9 = slot_value; break;
        case 10: G_060A6CE8_A = slot_value; break;
        case 11: G_060A6CE8_B = slot_value; break;
        case 12: G_060A6CE8_C = slot_value; break;
        case 13: G_060A6CE8_D = slot_value; break;
        case 14: G_060A6CE8_E = slot_value; break;
        case 15: G_060A6CE8_F = slot_value; break;
    }

    FUN_060afb14(0);

    saved_param = (u32)param;
    if (saved_param) {
        result = saved_param;
        field_4 = result;
        field_6 = result;
    } else {
        field_4 = 100;
        field_6 = 92;
    }

    FUN_060b0514(0x0000FFFF, G_0603351E, G_06033520, 0x0000FFFF, result, result, (u32)&field_4, (u32)&saved_param);

    FUN_060afbd8();
    FUN_060aeb48();

    G_06074430 = G_06033522;

    slot_index = G_0607AF8C;
    slot_value = 0x0002041C;
    G_0607AF8C = slot_index + 1;
    slot_index = slot_index - 1;

    switch (slot_index) {
        case 0: G_060A6CE8_0 = slot_value; break;
        case 1: G_060A6CE8_1 = slot_value; break;
        case 2: G_060A6CE8_2 = slot_value; break;
        case 3: G_060A6CE8_3 = slot_value; break;
        case 4: G_060A6CE8_4 = slot_value; break;
        case 5: G_060A6CE8_5 = slot_value; break;
        case 6: G_060A6CE8_6 = slot_value; break;
        case 7: G_060A6CE8_7 = slot_value; break;
        case 8: G_060A6CE8_8 = slot_value; break;
        case 9: G_060A6CE8_9 = slot_value; break;
        case 10: G_060A6CE8_A = slot_value; break;
        case 11: G_060A6CE8_B = slot_value; break;
        case 12: G_060A6CE8_C = slot_value; break;
        case 13: G_060A6CE8_D = slot_value; break;
        case 14: G_060A6CE8_E = slot_value; break;
        case 15: G_060A6CE8_F = slot_value; break;
    }
}
