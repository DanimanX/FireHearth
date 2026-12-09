/* ROM 0x06030DD4 */
// @func 0x06030DD4 DECOMPILED
#include "sh2.h"

extern u16 FUN_0600ada4(u16, u16, u16, u16, u16, u16);
extern void FUN_060b0940(u16, u16, u16, u16, u16, u16);

#define G_060A48EC (*(u16 *)0x060A48EC)
#define G_06030EF6 (*(u16 *)0x06030EF6)
#define G_06030EF8 (*(u16 *)0x06030EF8)

void FUN_06030dd4(u16 arg4, u16 arg5, u16 arg6, u16 arg7)
{
    u16 work_val;
    u16 result;
    u16 local_4;
    u16 local_2;
    u16 local_0;
    u16 local_6;
    u16 local_8;
    u16 local_10;
    u16 local_12;
    u16 local_14;
    u16 local_16;
    u16 local_18;
    u16 local_1a;
    u16 local_1c;
    u16 local_1e;
    u16 local_20;
    u16 local_22;
    u16 local_24;
    u16 local_26;
    u16 local_28;
    u16 local_2a;
    u16 local_2c;
    u16 local_2e;
    u16 local_30;
    u16 local_32;
    u16 local_34;

    work_val = G_060A48EC;
    local_0 = arg7;
    local_4 = arg6;
    result = FUN_0600ada4(arg5, 46, work_val + local_4, arg4, arg7, 0);

    local_2 = result;
    local_6 = local_4 << 2;
    local_8 = local_6 + arg4;
    local_a:
    local_2 = local_8;
    local_10 = arg5;
    local_12 = local_6 + arg5;
    local_14 = local_12 + local_4 - 1;
    local_16 = arg5;
    local_18 = local_12 - 1;
    local_1a = local_14;
    local_1c = local_18;
    local_1e = local_1a + local_0 - 1;
    local_20 = local_18;
    local_22 = local_1e;
    local_24 = local_1a + local_0;
    local_26 = local_24 + arg4 - 1;
    local_28 = local_18;
    local_2a = local_26 + G_06030EF6;
    local_2c = local_18;
    local_2e = local_2a;
    local_30 = G_06030EF8;
    local_32 = work_val;
    local_34 = local_32 + local_4;

    FUN_060b0940(local_2, local_30, local_34, local_2c, local_2e, 0);
}
