/* ROM 0x060B23E4 */
// @func 0x060B23E4 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(void *dest, const void *src);
extern void FUN_060b7a70(void *dest, u32 count, u8 fill_value);
extern u32 FUN_060b7b24(const void *src, void *dest);

u32 FUN_060b23e4(const void *src)
{
    u8 local_buf[24];
    u32 result;

    FUN_060b7a48(local_buf, src);
    FUN_060b7a70(local_buf + 16, 0, 0);
    result = FUN_060b7b24(local_buf, local_buf + 8);

    return result;
}
