/* ROM 0x060BE280 */
// @func 0x060BE280 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u8 *dest);
extern s32 FUN_060b7a5e(u32 mask, u8 *cmd);

/* CDC_SetFiltSubh: submit filter subheader command (cmd 0x42). */
s32 FUN_060be280(u32 filt, const u8 *subh)
{
    u8 local_buf[8];

    FUN_060b7a48(local_buf);

    local_buf[0] = 66;
    local_buf[1] = subh[1];
    local_buf[2] = subh[2];
    local_buf[3] = subh[4];
    local_buf[4] = (u8)filt;
    local_buf[5] = subh[0];
    local_buf[6] = subh[3];
    local_buf[7] = subh[5];

    return FUN_060b7a5e(64, local_buf);
}
