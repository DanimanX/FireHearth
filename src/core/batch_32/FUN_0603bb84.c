/* ROM 0x0603BB84 */
// @func 0x0603BB84 DECOMPILED
#include "sh2.h"

#define G_060A9444 (*(u32 *)0x060A9444)
#define G_060A9448 (*(u32 *)0x060A9448)
#define G_060A4D04 (*(u16 *)0x060A4D04)
#define G_060A4D0C (*(u8  *)0x060A4D0C)

extern void FUN_0603bdbc(u16 *param, u16 arg1);
extern void FUN_0603afb4(u16 arg1);
extern void FUN_0603d73c(u16 *param, u16 arg1);
extern void FUN_0603d6d8(u16 *param, u16 arg1);

void FUN_0603bb84(u16 item_index)
{
    u32 table_base;
    u32 entry_addr;
    u16 *local_buf;
    u16 *entry_ptr;
    u16 field_value;
    u16 scaled_index;
    u16 *target_entry;
    u16 *result_ptr;
    u16 call_arg;
    u16 byte_val;

    table_base = G_060A9444;
    entry_addr = table_base + (item_index << 2);

    local_buf = (u16 *)0;
    local_buf[0] = (u16)G_060A9444;
    local_buf[1] = (u16)G_060A9448;
    local_buf[2] = item_index;

    scaled_index = item_index << 2;
    target_entry = local_buf + 4 + scaled_index;

    entry_ptr = (u16 *)entry_addr;
    field_value = target_entry[1];
    call_arg = *entry_ptr;
    FUN_0603bdbc(&field_value, call_arg);

    if (G_060A4D04) {
        byte_val = G_060A4D0C;
        FUN_0603afb4(byte_val + 1);

        target_entry = local_buf + 4 + scaled_index;
        byte_val = G_060A4D0C;
        field_value = target_entry[1];
        call_arg = *entry_ptr;
        FUN_0603d73c(&field_value, call_arg);
    } else {
        target_entry = local_buf + 4 + scaled_index;
        field_value = target_entry[1];
        call_arg = *entry_ptr;
        FUN_0603d6d8(&field_value, call_arg);
    }
}