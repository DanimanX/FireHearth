/* ROM 0x060BE100 */
// @func 0x060BE100 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u8 *cmd);
extern s32 FUN_060b7a5e(u32 mask, u8 *cmd);

/* CDC_CdSetCon: connect CD device to filter (cmd 0x30). */
s32 FUN_060be100(u32 value)
{
    u8 cmd[8];

    FUN_060b7a48(cmd);
    cmd[0] = 48;
    cmd[4] = (u8)value;
    return FUN_060b7a5e(64, cmd);
}
