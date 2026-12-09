/* ROM 0x060B48C4 */
// @func 0x060B48C4 DECOMPILED
#include "sh2.h"

extern u32 FUN_060b553a(s32 error_code);
extern u32 FUN_060b546e(void);
extern u32 FUN_060b5638(u32 param4, u32 param5, u32 param6);
extern u32 FUN_060ba2c8(u32 param4);
extern u32 FUN_060ba2dc(u32 param4);

#define G_060B4910 (*(u32 *)0x060B4910)
#define G_060B490A (*(u16 *)0x060B490A)
#define G_060B498C (*(u32 *)0x060B498C)
#define G_060B4990 (*(u32 *)0x060B4990)

u32 FUN_060b48c4(s32 index)
{
    u32 *work_base;
    u32 *work_entry;
    u32 field8;
    u32 field12;
    u32 alloc_result;
    u32 alloc_ptr;
    u32 result;

    work_base = (u32 *)G_060B4910;
    work_entry = (u32 *)((u32)work_base + (u32)(s16)G_060B490A);

    field8 = work_entry[2];
    if (field8 != 0) {
        FUN_060b546e();
        alloc_result = (u32)0;
        if (alloc_result == 0) {
            field8 = work_entry[2];
            if (field8 != 0) {
                alloc_ptr = work_entry[0];
                if (alloc_ptr != 0) {
                    alloc_ptr = work_entry[2];
                    result = ((u32 (*)(u32))G_060B498C)(index);
                } else {
                    alloc_ptr = work_entry[2];
                    result = ((u32 (*)(u32))G_060B4990)(index);
                }
            } else {
                alloc_ptr = 0;
            }
        } else {
            FUN_060b553a(-19);
            return 0;
        }
    } else {
        field12 = work_entry[3];
        if (index >= 0 && index < (s32)field12) {
            FUN_060b553a(-10);
            return 0;
        }
        alloc_ptr = 0;
    }

    result = FUN_060b5638(alloc_result, alloc_ptr, index);
    if (result != 0) {
        FUN_060b553a(0);
    } else {
        FUN_060b553a(-10);
    }
    return result;
}
