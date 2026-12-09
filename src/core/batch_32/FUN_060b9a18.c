/* ROM 0x060B9A18 */
// @func 0x060B9A18 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b998c(void);

#define G_060B9A74 (*(u16 *)0x060B9A74)
#define G_060B9A76 (*(u16 *)0x060B9A76)

u32 FUN_060b9a18(u32 *p_struct)
{
    u32 struct_base;
    u32 saved_stack_mask;
    u32 new_sr;
    u32 result;

    struct_base = *p_struct;
    struct_base += 52;

    saved_stack_mask = (G_060B9A74 >> 4) & 0xF;

    new_sr = (G_060B9A74 & 0xF0) | 0xF0;
    __asm__ volatile ("ldc %0, sr" :: "r"(new_sr));

    FUN_060b998c();

    result = struct_base - *(u32 *)(G_060B9A76 + struct_base);

    new_sr = (G_060B9A74 & 0xF0) | ((saved_stack_mask & 0xF) << 4);
    __asm__ volatile ("ldc %0, sr" :: "r"(new_sr));

    return result;
}
