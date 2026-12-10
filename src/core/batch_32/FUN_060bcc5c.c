/* ROM 0x060BCC5C */
// @func 0x060BCC5C DECOMPILED
#include "sh2.h"

#define G_060C47F8 (*(u32 *)0x060C47F8)
#define G_060BCFE  (*(u16 *)0x060BCCFE)
#define G_0000FBFF (*(u32 *)0x0000FBFF)

extern u32 FUN_060bd840(void);
extern u32 FUN_060bd810(u16);
extern u32 FUN_060b7814(u32);
extern u32 FUN_060bc840(u32);
extern u32 FUN_06055c34(u32, u32, u32);
extern u32 FUN_060bcd4e(u32);
extern u32 FUN_060bcdc6(u32, u32, u32);

u32 FUN_060bcc5c(void)
{
    u32 *work_ram;
    u32 *local_buf;
    u32 slot_index;
    u32 slot_count;
    u32 slot_limit;
    u32 result;
    u32 i;
    u32 buf_val;
    u32 field_val;
    u32 tmp;

    slot_index = 0;
    slot_count = 8;
    slot_limit = 30;
    work_ram = (u32 *)G_060C47F8;
    local_buf = &slot_index;

    if (work_ram[15] != 0) {
        work_ram[15] = work_ram[15] - 1;
        if ((s32)work_ram[15] >= 0) {
            FUN_060bd840();
            return 3;
        }
    }

    result = FUN_060bd810(G_060BCFE);
    if (result != 1) {
        FUN_060b7814(G_0000FBFF);
        FUN_060bc840((u32)(work_ram + 16));

        field_val = work_ram[19];
        if (field_val != 0) {
            tmp = work_ram[20];
            result = ((u32 (*)(u32, u32))tmp)((u32)work_ram, 20);
        } else {
            buf_val = local_buf[1];
            field_val = (buf_val & 0xF) == 10 ? 12 : 2;
        }
    } else {
        FUN_060bc840((u32)(local_buf + 1));
        buf_val = local_buf[1];
        field_val = (buf_val & 0xF) == 10 ? 12 : 2;
    }

    for (i = 0; i < slot_count; i++) {
        result = FUN_060bcd4e(i);
        if (result != 0) {
            break;
        }
        tmp = FUN_060bcdc6((u32)(work_ram + 16), (u32)(local_buf + 1), 12);
        if ((s32)tmp < 0) {
            return tmp;
        }
        if ((s32)local_buf[0] <= (s32)slot_limit) {
            return 1;
        }
    }

    if ((s32)slot_index >= 0) {
        return 1;
    }
    return 0;
}
