/* ROM 0x060BB8E2 */
// @func 0x060BB8E2 DECOMPILED
#include "sh2.h"

extern u32 FUN_060bc840(u32 *p);

/* Processes a 16-bit value through a helper, optionally stores it,
   then dispatches on a 4-bit index to return a result code. */
u32 FUN_060bb8e2(u32 *param_a, u32 *param_b, u32 *table_base)
{
    u32 helper_result;
    u32 stored_value;
    u32 index;

    helper_result = FUN_060bc840(param_a);

    if (param_b != 0) {
        *(u16 *)param_b = (u16)helper_result;
    }

    if (param_a != 0) {
        stored_value = *(u32 *)(param_a + 2);
        *(u32 *)param_a = stored_value;
    }

    if ((helper_result & 0x20) != 0) {
        return 3;
    }

    index = ((u8)table_base[2]) & 0xF;

    switch (index) {
    case 0:
        return 2;
    case 1:
        return 0;
    case 2:
        return 0;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 2;
    case 6:
        return 1;
    case 7:
        return 3;
    case 8:
        return 1;
    default:
        return 3;
    }
}
