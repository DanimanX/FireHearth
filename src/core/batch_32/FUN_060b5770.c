/* ROM 0x060B5770 */
// @func 0x060B5770 DECOMPILED
#include "sh2.h"

#define G_060B5808 (*(u32 *)0x060B5808)
#define G_060B57FA (*(u16 *)0x060B57FA)
#define G_060B57FC (*(u16 *)0x060B57FC)
#define G_060B57FE (*(u16 *)0x060B57FE)
#define G_060B5800 (*(u16 *)0x060B5800)
#define G_060B5802 (*(u16 *)0x060B5802)
#define G_060B5804 (*(u16 *)0x060B5804)
#define G_060B580C (*(u32 *)0x060B580C)

extern s32 FUN_060b568c(u32 *arg);
extern void FUN_06055f78(u32 *dest, u32 *src, u32 count);

s32 FUN_060b5770(u32 *out_struct)
{
    u32 *work_ram_base;
    u32 *entry;
    u32 *data_ptr;
    s32 result;

    work_ram_base = (u32 *)G_060B5808;
    entry = (u32 *)((u32 *)*work_ram_base)[G_060B57FA];

    if (!(entry[0] & 1))
        return -2;

    result = FUN_060b568c(work_ram_base + G_060B57FC);
    if (result == 0)
        return result;

    data_ptr = work_ram_base + G_060B57FC + G_060B57FE;
    FUN_06055f78(out_struct, data_ptr + 6, 4);

    data_ptr = (u32 *)(out_struct[0] + G_060B5800);
    out_struct[0] = (u32)data_ptr;

    if ((s32)data_ptr < (s32)G_060B5802)
        return -3;

    FUN_06055f78(out_struct + 4, data_ptr + 14, 4);

    if (out_struct[1] < 0)
        return -3;

    out_struct[2] = 0;
    out_struct[3] = G_060B5804;
    out_struct[2] = 0;
    out_struct[2] = 0;

    return 0;
}
