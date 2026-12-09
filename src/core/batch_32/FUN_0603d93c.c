/* ROM 0x0603D93C */
// @func 0x0603D93C DECOMPILED
#include "sh2.h"

extern void FUN_0603bdbc(u32 *dest, u32 *src, u32 count);

#define G_060A9494 (*(u32 *)0x060A9494)
#define G_060A4D0B (*(u8 *)0x060A4D0B)

void FUN_0603d93c(u32 *dest_struct, u32 *src_base)
{
    u32 local_buf[3];
    s8 table_index;
    s8 offset;
    u32 *table_base;
    u32 *entry_ptr;
    u32 count;

    table_base = &G_060A9494;
    table_index = (s8)G_060A4D0B;

    local_buf[0] = table_base[0];
    local_buf[1] = table_base[1];
    local_buf[2] = table_base[2];

    offset = (s8)((table_index << 1) + (table_index << 3));

    entry_ptr = (u32 *)((u8 *)local_buf + offset);
    count = 14 + 57;
    FUN_0603bdbc(dest_struct, entry_ptr, count);

    offset = (s8)((table_index << 1) + (table_index << 3));

    entry_ptr = (u32 *)((u8 *)local_buf + offset);
    count = 14 + 58;
    FUN_0603bdbc(dest_struct, entry_ptr, count);

    offset = (s8)((table_index << 1) + (table_index << 3));

    entry_ptr = (u32 *)((u8 *)local_buf + offset);
    count = 14 + 59;
    FUN_0603bdbc(dest_struct, entry_ptr, count);

    offset = (s8)((table_index << 1) + (table_index << 3));

    entry_ptr = (u32 *)((u8 *)local_buf + offset);
    count = 14 + 60;
    FUN_0603bdbc(dest_struct + 18, entry_ptr, count);
}
