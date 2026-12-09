/* ROM 0x0602C4FC */
// @func 0x0602C4FC DECOMPILED
#include "sh2.h"

#define G_0609D140 (*(u32 *)0x0609D140)
#define G_060A6CE8 (*(u32 *)0x060A6CE8)
#define G_0607AF8C (*(u8  *)0x0607AF8C)
#define G_0609D150 (*(s16 *)0x0609D150)

extern void FUN_060b4954(void);

void FUN_0602c4fc(void)
{
    u32 *source_ptr;
    u32 *dest_table;
    u32 loop_counter;
    u32 cmd_value;
    u32 *cmd_table;
    u32 cmd_byte;
    s16 result;
    u8 slot_index;

    source_ptr = &G_0609D140;
    dest_table = &G_060A6CE8;
    slot_index = G_0607AF8C;

    G_0607AF8C = slot_index + 1;
    dest_table[(slot_index & 0xFF) * 4] = 0x00030198;

    result = G_0609D150;
    if (result >= 0) {
        loop_counter = 4;
        cmd_table = &G_0609D140;
        slot_index = G_0607AF8C;
        G_0607AF8C = slot_index + 1;
        dest_table[(slot_index & 0xFF) * 4] = 0x0003019A;
        cmd_value = 0x000301A9;
        cmd_byte = cmd_value - 2;

        do {
            dest_table[(slot_index & 0xFF) * 4] = cmd_byte;
            FUN_060b4954();
            slot_index = G_0607AF8C;
            G_0607AF8C = slot_index + 1;
            dest_table[(slot_index & 0xFF) * 4] = cmd_value;
            slot_index = G_0607AF8C;
            cmd_byte = cmd_value - 2;
            loop_counter--;
        } while (loop_counter > 0);

        result = -1;
        slot_index = G_0607AF8C;
        G_0607AF8C = slot_index + 1;
        dest_table[(slot_index & 0xFF) * 4] = 0x000301AC;
        G_0609D150 = result;
    }

    slot_index = G_0607AF8C;
    G_0607AF8C = slot_index + 1;
    dest_table[(slot_index & 0xFF) * 4] = 0x000301B0;
}
