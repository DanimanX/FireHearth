/* ROM 0x0604104C */
// @func 0x0604104C DECOMPILED
#include "sh2.h"

extern u32 FUN_06007ba2(s32 id);
extern void FUN_06055f78(void *dst, u32 src, s32 size);
extern s32 FUN_06007ac8(s32 dst_id, s32 count, u32 src);

s32 FUN_0604104c(u8 *base, u8 slot, u8 idx, u32 param4)
{
    u32 table_addr;
    s32 bank;
    u8 *entry;
    u32 *init_flag;
    u32 pal_ptr;

    table_addr = *(u32 *)(base + 8) + (u32)base;
    bank = 0;
    if (slot >= 3) {
        slot = (u8)(slot - 3);
        bank = 1;
    }

    entry = (u8 *)0x060A6968 + (s16)((s32)slot * 160);
    *(u32 *)(entry + 0) = table_addr;
    *(s16 *)(entry + 6) = (s16)(u8)idx;
    *(s16 *)(entry + 10) = -1;
    *(s16 *)(entry + 14) = 1;
    *(s16 *)(entry + 8) = -1;
    *(s16 *)(entry + 16) = 1;
    *(s16 *)(entry + 18) = (s16)bank;
    *(u32 *)(entry + 152) = param4;

    init_flag = (u32 *)0x060A6B4C;
    if (*init_flag == 0) {
        *init_flag = 1;
        pal_ptr = FUN_06007ba2(0x0340);
        FUN_06055f78((void *)0x060A6B50, pal_ptr, 0x00C0);
    }

    return FUN_06007ac8(((s32)slot << 5) + 0x0340, 32,
                        table_addr + (u32)idx * 76 + 12);
}
