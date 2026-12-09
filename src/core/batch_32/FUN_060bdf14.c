/* ROM 0x060BDF14 */
// @func 0x060BDF14 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u8 *dest, u8 *src);
extern void FUN_060b7a5e(u8 *dest, u8 *src);

#define G_060BDFAC (*(u16 *)0x060BDFAC)

void FUN_060bdf14(u32 *param_a, u32 param_b, u32 param_c)
{
    u8 local_buf[12];
    u8 *local_ptr;
    u8 *dest_ptr;

    local_buf[0] = (u8)(*param_a);
    local_buf[1] = (u8)(*param_a >> 8);
    local_buf[2] = (u8)(*param_a >> 16);
    local_buf[3] = (u8)(*param_a >> 24);
    local_buf[4] = (u8)(param_b);
    local_buf[5] = (u8)(param_b >> 8);
    local_buf[6] = (u8)(param_b >> 16);
    local_buf[7] = (u8)(param_b >> 24);
    local_buf[8] = (u8)(param_c);
    local_buf[9] = (u8)(param_c >> 8);
    local_buf[10] = (u8)(param_c >> 16);
    local_buf[11] = (u8)(param_c >> 24);

    local_ptr = local_buf + 12;
    dest_ptr = local_buf;
    FUN_060b7a48(dest_ptr, local_ptr);

    local_ptr = local_buf + 12;
    dest_ptr = local_buf;
    dest_ptr[0] = 98;
    dest_ptr[1] = 0;
    *(u16 *)(dest_ptr + 2) = (u16)(param_b & 0xFFFF);
    dest_ptr[4] = (u8)(*param_a & 0xFF);
    *(u16 *)(dest_ptr + 6) = (u16)(param_c & 0xFFFF);

    dest_ptr = local_buf;
    FUN_060b7a5e(dest_ptr, local_ptr);
}
