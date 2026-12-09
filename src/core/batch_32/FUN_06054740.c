/* ROM 0x06054740 */
// @func 0x06054740 DECOMPILED
#include "sh2.h"

extern s32 FUN_0602ba5c(s32 a, s32 b);

#define G_060A481C (*(u32 *)0x060A481C)
#define G_06083814 ((u16 *)0x06083814)

void FUN_06054740(u8 *obj)
{
    u8 type = obj[25];
    u8 field_60 = obj[96];
    s32 table_index = (s32)type << 1;
    s32 base = (s32)G_06083814[table_index];
    s32 default_val = 0;
    s32 result;
    s32 diff;
    s32 val;
    u32 *work;

    if (type == 0 || type == 1) {
        s32 offset_hi = (s32)(s16)((obj[32] + 0x8000) >> 16);
        s32 offset_lo = (s32)(s16)((obj[28] + 0x8000) >> 16);
        result = FUN_0602ba5c(offset_lo, offset_hi + base);

        if (result < 128) {
            s32 obj_val = (s32)obj[32];
            s32 work_val = (s32)(*(u32 *)(G_060A481C + 32));
            diff = obj_val - work_val;
            if (diff >= 0) {
                result = diff;
            } else {
                result = work_val - obj_val;
            }
            result = (s32)(s16)(result >> 16);
        } else {
            result = default_val;
        }

        if (result < 8) {
            work = (u32 *)G_060A481C;
            if ((s32)work[7] >= (s32)obj[28]) {
                obj[25] = 3;
            } else {
                obj[25] = 2;
            }
        }
    } else if (type == 2 || type == 3) {
        s32 offset_hi = (s32)(s16)((obj[32] + 0x8000) >> 16);
        s32 offset_lo = (s32)(s16)((obj[28] + 0x8000) >> 16);
        result = FUN_0602ba5c(offset_lo + base, offset_hi);

        if (result < 128) {
            s32 obj_val = (s32)obj[28];
            s32 work_val = (s32)(*(u32 *)(G_060A481C + 28));
            diff = obj_val - work_val;
            if (diff >= 0) {
                result = diff;
            } else {
                result = work_val - obj_val;
            }
            result = (s32)(s16)(result >> 16);
        } else {
            result = default_val;
        }

        if (result < 8) {
            work = (u32 *)G_060A481C;
            if ((s32)work[8] < (s32)obj[32]) {
                obj[25] = 1;
            } else {
                obj[25] = 0;
            }
        }
    }
}
