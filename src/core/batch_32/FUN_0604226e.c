/* ROM 0x0604226E */
// @func 0x0604226E DECOMPILED
#include "sh2.h"

#define G_0604231E (*(u16 *)0x0604231E)
#define G_06042330 (*(u32 *)0x06042330)
#define G_06042334 (*(u32 *)0x06042334)

/* Processes a byte value: if it equals 10, increments a counter at offset 7;
   if it is in range [16,32), stores a computed value at offset 8;
   otherwise performs a multiply-and-copy loop using lookup tables. */
void FUN_0604226e(u8 *struct_base, u8 byte_value)
{
    u8 byte_masked = byte_value & 0xFF;
    u8 counter;
    u8 field4;
    u8 field6;
    u8 field8;
    u32 table_base;
    u32 lookup_base;
    u32 *dest;
    u32 product;
    u32 index;
    u32 stride;
    u32 i;
    u32 offset;
    u32 shifted;

    if (byte_masked == 10) {
        struct_base[6] = 0;
        counter = struct_base[7];
        counter = counter + 1;
        struct_base[7] = counter;
        return;
    }

    if (byte_masked >= 16 && byte_masked < 32) {
        offset = G_0604231E + byte_masked;
        struct_base[8] = (u8)offset;
        return;
    }

    counter = struct_base[7];
    field4 = struct_base[4];
    field6 = struct_base[6];
    field8 = struct_base[8];

    /* Compute index from (byte_masked - 32) * field4 */
    index = (u32)((s32)byte_masked - 32);
    index = index << 2;
    index = index << 1;
    table_base = G_06042330;
    index = index + table_base;

    /* product = field4 * counter (unsigned 16x16 multiply) */
    product = (u32)field4 * (u32)counter;
    product = product << 2;
    product = product << 1;

    /* Increment counter at offset 6 */
    field6 = field6 + 1;
    struct_base[6] = field6;

    /* Add (field6 - 1) shifted left by 3 to product */
    offset = field6 - 1;
    offset = offset << 3;
    product = product + offset;

    /* dest = struct_base[0..3] (pointer) + product */
    dest = (u32 *)(*(u32 *)struct_base + product);

    /* stride = field4 << 2 */
    stride = (u32)field4 << 2;

    lookup_base = G_06042334;
    i = 8;

    do {
        i = i - 1;
        index = (u32)struct_base[i];
        index = index << 2;
        product = *(u32 *)((u8 *)lookup_base + index);
        product = product * (u32)field8;
        *dest = product;
        dest = dest + stride;
    } while (i != 0);
}
