/* ROM 0x0601CF08 */
// @func 0x0601CF08 DECOMPILED
#include "sh2.h"

extern void FUN_0601d0b8(u32 index, u8 value);
extern void FUN_0601d138(u32 index, u8 value);
extern void FUN_0601d198(u8 value);

#define G_060BFC4A (*(u8 *)0x060BFC4A)
#define G_060BFC30 (*(u8 *)0x060BFC30)

void FUN_0601cf08(void)
{
    u32 loop_count;
    u32 iteration;
    u32 entry_offset;
    u32 table_base;
    u8 byte_val;

    table_base = 0x060BFC4A;

    for (iteration = 0; iteration < 3; iteration++) {
        entry_offset = (iteration * 5) << 1;

        byte_val = *(u8 *)(table_base + entry_offset + 1);
        FUN_0601d0b8(iteration, byte_val);

        byte_val = *(u8 *)(table_base + entry_offset + 3);
        FUN_0601d138(iteration, byte_val);
    }

    byte_val = G_060BFC30;
    FUN_0601d198(byte_val);
}
