/* Translation unit tu_06054740 (0x06054740..0x0605488C) */
#include "sh2.h"

extern s32 FUN_0602ba5c(s32 a, s32 b);

/* @func 0x06054740 DECOMPILED */
void FUN_06054740(u8 *obj)
{
    u8 type = obj[25];
    s32 base = ((s16 *)0x06083814)[type];
    s32 result;
    s32 diff;
    u32 work;

    if (type == 0 || type == 1) {
        s32 offset_hi = (s16)((*(u32 *)(obj + 32) + 0x8000) >> 16);
        s32 offset_lo = (s16)((*(u32 *)(obj + 28) + 0x8000) >> 16);
        result = FUN_0602ba5c(offset_lo, offset_hi + base);

        if ((result & 127) == 0) {
            s32 obj_val = *(s32 *)(obj + 32);
            s32 work_val = *(s32 *)(*(u32 *)0x060A481C + 32);
            diff = obj_val - work_val;
            if (diff >= 0) {
                result = diff;
            } else {
                result = work_val - obj_val;
            }
            result = (s16)((u32)result >> 16);
        } else {
            result = 0;
        }

        if (result < 8) {
            work = *(u32 *)0x060A481C;
            if (*(s32 *)(obj + 28) >= *(s32 *)(work + 28)) {
                obj[25] = 3;
            } else {
                obj[25] = 2;
            }
        }
    } else if (type == 2 || type == 3) {
        s32 offset_hi = (s16)((*(u32 *)(obj + 32) + 0x8000) >> 16);
        s32 offset_lo = (s16)((*(u32 *)(obj + 28) + 0x8000) >> 16);
        result = FUN_0602ba5c(offset_lo + base, offset_hi);

        if ((result & 127) == 0) {
            s32 obj_val = *(s32 *)(obj + 28);
            s32 work_val = *(s32 *)(*(u32 *)0x060A481C + 28);
            diff = obj_val - work_val;
            if (diff >= 0) {
                result = diff;
            } else {
                result = work_val - obj_val;
            }
            result = (s16)((u32)result >> 16);
        } else {
            result = 0;
        }

        if (result < 8) {
            work = *(u32 *)0x060A481C;
            if (*(s32 *)(obj + 32) < *(s32 *)(work + 32)) {
                obj[25] = 1;
            } else {
                obj[25] = 0;
            }
        }
    }
}

/* @func 0x06054838 DECOMPILED */
u32 FUN_06054838(u32 a)
{
    s32 *origin = (s32 *)0x060A1458;
    s32 dx, dy;

    dx = *(s32 *)(a + 8) - origin[0];
    if (dx < 0)
        return 0;
    if (dx > 0x01400000)
        return 0;

    dy = *(s32 *)(a + 12) - origin[1];
    if (dy < 0)
        return 0;
    if (dy > 0x00E00000)
        return 0;

    return 1;
}
