/* ROM 0x06026FFC */
// @func 0x06026FFC DECOMPILED
#include "sh2.h"

extern void FUN_06026dac(u32 *dest, u32 source, u32 word_count);
extern void FUN_06026eca(u32 *dest, u32 source, u32 word_count);

#define G_0609C0E0 ((u32 *)0x0609C0E0)
#define G_0609BF78 ((u32 *)0x0609BF78)
#define G_0609C0B0 ((u32 *)0x0609C0B0)

void FUN_06026ffc(u32 *dest, u32 source, u32 index)
{
    u32 *table_base;
    u32 *src_ptr;
    u32 *dst_ptr;
    u32 offset;
    u32 word_count;
    u32 product;
    u32 i;

    FUN_06026dac(dest, source, 2);

    table_base = G_0609C0E0;

    if (table_base[5] != 0) {
        FUN_06026eca(dest, table_base[4], 2);

        dst_ptr = G_0609BF78 + index * 52;
        src_ptr = dst_ptr;

        FUN_06026dac(dest, (u32)src_ptr, 2);
        FUN_06026dac(dest, (u32)(src_ptr + 2), 2);
        FUN_06026dac(dest, (u32)(src_ptr + 4), 2);
        FUN_06026dac(dest, (u32)(src_ptr + 6), 2);
        FUN_06026dac(dest, (u32)(src_ptr + 8), 2);
        FUN_06026dac(dest, (u32)(src_ptr + 10), 2);
        FUN_06026dac(dest, (u32)(src_ptr + 12), 2);
        FUN_06026dac(dest, (u32)(src_ptr + 14), 2);

        if (index != 4) {
            dst_ptr = G_0609BF78 + index * 52;
            word_count = dst_ptr[1];
            product = dst_ptr[0] * word_count;
            FUN_06026dac(dest, (u32)(dst_ptr + 16), product);
        }
    }

    if (table_base[9] != 0) {
        FUN_06026eca(dest, table_base[8], 2);

        offset = index * 16;
        dst_ptr = G_0609C0B0 + offset;
        FUN_06026dac(dest, (u32)dst_ptr, 4);
        FUN_06026dac(dest, (u32)(dst_ptr + 4), 2);
    }
}
