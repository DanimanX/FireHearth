/* ROM 0x060BE280 */
// @func 0x060BE280 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u8 *dest);
extern void FUN_060b7a5e(u8 *dest, u32 value);

void FUN_060be280(u8 *source, u8 *dest)
{
    u8 local_buf[8];

    FUN_060b7a48(source);

    local_buf[0] = 66;
    local_buf[1] = source[1];
    local_buf[2] = source[2];
    local_buf[3] = source[4];
    local_buf[4] = (u8)(source[0] & 0xFF);
    local_buf[5] = source[0];
    local_buf[6] = source[3];
    local_buf[7] = source[5];

    FUN_060b7a5e(dest, 64);
}
