/* ROM 0x06017054 */
// @func 0x06017054 DECOMPILED
#include "sh2.h"

#define G_060A481C (*(u32 *)0x060A481C)
#define G_06017182 (*(u16 *)0x06017182)
#define G_060BFC4A (*(u32 *)0x060BFC4A)
#define G_0605DA2C (*(u32 *)0x0605DA2C)
#define G_06017184 (*(u16 *)0x06017184)

void FUN_06017054(u32 flag)
{
    u32 *base_ptr;
    u8 byte_val;
    u32 offset_a;
    u32 table_b;
    u32 offset_b;
    u32 table_c;
    u8 byte_from_c;
    u32 shifted;
    u32 index;
    u32 addr;

    base_ptr = (u32 *)G_060A481C;
    byte_val = *(u8 *)((u8 *)base_ptr + G_06017182);

    offset_a = byte_val;
    offset_b = byte_val;
    table_b = G_060BFC4A;
    table_c = G_0605DA2C;

    offset_a = offset_a * 4;
    offset_a = offset_a + offset_b;
    offset_a = offset_a << 1;
    offset_b = offset_b * 4;
    offset_a = (u32)(s8)(offset_a & 0xFF);
    offset_b = offset_b << 1;

    byte_from_c = *(u8 *)((u8 *)table_b + offset_a);
    addr = table_c + offset_b;

    shifted = byte_from_c << 1;
    addr = addr + shifted;

    if (flag) {
        byte_from_c = *(u8 *)(addr + 1);
        addr = G_06017184 + (u32)base_ptr;
        *(u8 *)addr = byte_from_c;
    } else {
        byte_from_c = *(u8 *)addr;
        addr = G_06017184;
        *(u8 *)((u8 *)base_ptr + addr) = byte_from_c;
    }
}
