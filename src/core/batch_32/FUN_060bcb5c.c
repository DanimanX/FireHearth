/* ROM 0x060BCB5C */
// @func 0x060BCB5C DECOMPILED
#include "sh2.h"

extern s32 FUN_060b2284(u32 *pOut, u32 *pOut2);
extern s32 FUN_060b223c(u32 value);
extern s32 FUN_060bd810(u16 value);
extern s32 FUN_060b22e6(u32 value);

s32 FUN_060bcb5c(u32 param_r4, u32 param_r5)
{
    u32 local_0;
    u32 local_4;
    u32 local_8;
    u32 local_12;
    u32 result;
    u16 table_base;
    s32 status;
    u32 end_addr;

    local_0 = param_r4;
    local_4 = 0;
    table_base = *(u16 *)0x060BCB88;
    local_12 = param_r5;

    status = FUN_060b2284(&local_8, &local_12);
    if (status != 0) {
        return -11;
    }

    if (local_0 >= local_8 && local_0 <= local_8 + local_4 - 1) {
        status = FUN_060b223c(23);
        if (status != 0) {
            return -11;
        }
        do {
            status = FUN_060bd810(table_base);
            if (status == 0) {
                break;
            }
        } while (1);

        status = FUN_060b2284(&local_8, &local_12);
        if (status == 0 && local_0 >= local_8 && local_0 <= local_8 + local_4 - 1) {
            status = FUN_060b22e6(local_0);
            if (status != 0) {
                return -11;
            }
            result = local_8;
            if (result != 0) {
                if (local_0 == local_8 + local_4 - 1) {
                    /* final iteration */
                }
            }
            return result;
        }
        return -11;
    }

    return -11;
}
