/* ROM 0x06005A10 */
// @func 0x06005A10 DECOMPILED
#include "sh2.h"

#define G_06056AA4 (*(u32 *)0x06056AA4)
#define G_060BFBCC (*(u32 *)0x060BFBCC)
#define G_060A7230 (*(u32 *)0x060A7230)
#define G_060D0000 (*(u32 *)0x060D0000)
#define G_06056AE4 (*(u32 *)0x06056AE4)
#define G_060BFBD6 (*(u32 *)0x060BFBD6)

extern void FUN_06042e00(u32 *p);
extern void FUN_06042e04(void);
extern u32 FUN_06055958(u32 index, u32 divisor);
extern u32 FUN_06055ab4(u32 index, u32 divisor);
extern u32 FUN_06006a50(u32 value);
extern void FUN_060067f0(u32 *p, u32 *q);
extern void FUN_06006b20(void);

void FUN_06005a10(void)
{
    u32 *string_table_base;
    u32 *target_ptr;
    u32 *current_ptr;
    u32 char_value;
    u32 slot_index;
    u32 digit_value;
    u32 max_slots;
    u32 combined_flag;
    u32 stored_value;
    u32 *result_ptr;
    u32 *dest_ptr;

    slot_index = 0;
    string_table_base = (u32 *)0x06056AA4;
    target_ptr = (u32 *)0x060BFBCC;
    char_value = *(u16 *)target_ptr;
    max_slots = 16;

    while (slot_index < max_slots) {
        current_ptr = (u32 *)(string_table_base + (slot_index << 2));
        while (1) {
            if (*(u8 *)current_ptr == (u8)char_value) {
                current_ptr = current_ptr + 1;
                goto found_match;
            }
            current_ptr = current_ptr + 1;
            if (*(u8 *)current_ptr == (u8)-1) {
                slot_index = slot_index + 1;
                break;
            }
        }
    }

found_match:
    dest_ptr = (u32 *)0x060A7230;
    FUN_06042e00(dest_ptr);
    FUN_06042e04();

    combined_flag = 0x80000000 | slot_index;
    stored_value = G_060D0000;
    if (stored_value == combined_flag) {
        return;
    }

    result_ptr = (u32 *)0x06056AE4;
    digit_value = FUN_06055958(slot_index, 10);
    FUN_06055ab4(slot_index, 10);
    *(u8 *)(result_ptr + 2) = (u8)(digit_value + 48);
    digit_value = FUN_06055ab4(slot_index, 10);
    digit_value = FUN_06006a50(digit_value + 48);
    *(u8 *)(result_ptr + 3) = (u8)digit_value;

    dest_ptr = (u32 *)0x060D0000;
    FUN_060067f0(dest_ptr, result_ptr);

    G_060BFBD6 = 0x060BFBD6;
    FUN_06006b20();
}
