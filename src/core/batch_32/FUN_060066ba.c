/* ROM 0x060066BA */
// @func 0x060066BA DECOMPILED
#include "sh2.h"

extern u32 FUN_06006786(u32 a, u32 b);
extern u32 FUN_06006664(u32 a);
extern void FUN_06006706(u32 a);

u32 FUN_060066ba(u32 src_base, u32 count)
{
    u32 result;
    u32 i;
    u32 j;
    u8 *src;
    u8 *dst;

    FUN_06006786(0, 0);
    result = FUN_06006664(count);

    if (result == 0) {
        return 0;
    }

    i = 0;
    j = 0;
    src = (u8 *)src_base;
    dst = (u8 *)0;

    while (i < count) {
        if (j >= result) {
            break;
        }
        *dst = *src;
        i++;
        src++;
        dst++;
        j++;
    }

    FUN_06006706(src_base);

    return result;
}
