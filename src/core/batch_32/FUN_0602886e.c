/* ROM 0x0602886E */
// @func 0x0602886E DECOMPILED
#include "sh2.h"

extern void FUN_060b1b94(u32 *dst, u32 src, u32 count, u32 bios_flag);

void FUN_0602886e(u32 *dest_ptr, u32 src_addr, u32 src_size, u32 dest_size, u32 dest_addr)
{
    u32 size_diff;
    u32 adjusted_src;
    u32 adjusted_dest;
    u32 result;
    u32 *dest_ptr_copy;
    u32 *dest_ptr_store;

    size_diff = dest_size - src_size;
    dest_ptr_copy = dest_ptr;

    adjusted_src = src_addr - size_diff;
    adjusted_dest = dest_addr - size_diff;

    FUN_060b1b94(&adjusted_src, adjusted_src, src_size, 0x0000B505);
    FUN_060b1b94(&adjusted_dest, adjusted_dest, src_size, 0x0000B505);

    result = adjusted_src + src_addr;
    *dest_ptr_copy = result;

    result = adjusted_dest + dest_addr;
    dest_ptr_copy[1] = result;

    *dest_ptr = *dest_ptr_copy;
    dest_ptr[1] = dest_ptr_copy[1];
}
