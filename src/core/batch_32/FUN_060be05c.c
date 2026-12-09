/* ROM 0x060BE05C */
// @func 0x060BE05C DECOMPILED
#include "sh2.h"

#define G_060BE0F0 (*(u16 *)0x060BE0F0)

extern void FUN_060b7a48(u8 *dest, u16 arg1, u16 arg2, u8 arg3, u16 arg4, u16 count);
extern void FUN_060b7a5e(u8 *dest, u16 count);

void FUN_060be05c(u16 param1, u16 param2, u16 param3, u8 param4)
{
    u8 local_buf[16];

    local_buf[0] = 102;
    local_buf[1] = (u8)param4;
    local_buf[2] = param2;
    local_buf[3] = param2 >> 8;
    local_buf[4] = (u8)param1;
    local_buf[5] = param1 >> 8;
    local_buf[6] = param3;
    local_buf[7] = param3 >> 8;

    FUN_060b7a48(local_buf, param1, param2, param4, param3, 16);
    FUN_060b7a5e(local_buf, G_060BE0F0);
}
