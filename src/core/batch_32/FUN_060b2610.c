/* ROM 0x060B2610 */
// @func 0x060B2610 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b7a48(u32 *dst, u32 *src);
extern u32 cdc_clr_hirq(u32 count);
extern u32 FUN_060b7a5e(u32 type, u32 *params);
extern u32 cdc_wait_hirq(void);

#define G_060B26AA (*(u16 *)0x060B26AA)

/* Builds a parameter block from four arguments, then allocates and initializes
   a resource based on the low bits of the first argument. */
u32 FUN_060b2610(u32 arg0, u32 arg1, u32 arg2, u32 arg3)
{
    u32 local_buf[11];
    u32 result;
    u32 count;

    local_buf[0] = 0;
    local_buf[1] = arg0;
    local_buf[2] = arg1;
    local_buf[3] = arg2;
    local_buf[4] = arg3;

    FUN_060b7a48(&local_buf[5], &local_buf[0]);

    local_buf[5] = 4;
    local_buf[6] = arg0 & 0xFF;
    local_buf[7] = (local_buf[7] & 0x0000FFFFu) | ((arg1 & 0xFFFFu) << 16);
    local_buf[9] = arg2 & 0xFF;
    local_buf[10] = arg3 & 0xFF;

    if ((arg0 & 129) == 1) {
        count = G_060B26AA;
    } else {
        count = local_buf[0];
    }

    while ((s32)count >= 0) {
        count = local_buf[0] - 1;
        local_buf[0] = count;
    }

    cdc_clr_hirq(65);

    result = FUN_060b7a5e(64, &local_buf[5]);

    if (result == 0) {
        cdc_wait_hirq();
    }

    return result;
}
