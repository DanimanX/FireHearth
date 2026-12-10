/* ROM 0x060BA0DA */
// @func 0x060BA0DA DECOMPILED
#include "sh2.h"

extern u32 FUN_060b9a62(void);

void FUN_060ba0da(u8 **handle_ptr, s32 *out_time, s32 *out_frame)
{
    u8 *obj;
    u8 *sub;
    u8 *info;
    s32 state;
    u32 f;
    u32 d;
    u32 m;
    u32 rem_f;
    u32 rem_m;
    u32 t;

    obj = *handle_ptr;
    sub = obj + 52;
    info = *(u8 **)(obj + 320);
    state = *(s32 *)(sub + 4);

    switch (state) {
    case -1:
    case 0:
        *out_frame = -1;
        *out_time = -1;
        break;
    case 1:
        if (*(s32 *)(sub + 48) != 0) {
            *out_frame = -1;
            *out_time = -1;
            break;
        }
        f = *(u32 *)(sub + 144);
        *out_frame = (s32)f;
        d = *(u32 *)(sub + 124);
        m = *(u32 *)(info + 56);
        rem_f = f % d;
        rem_m = m % d;
        t = (f / d) * m + rem_f * (m / d) + (rem_f * rem_m) / d;
        *out_time = (s32)t;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        if (*(s32 *)(sub + 48) != 0) {
            *out_frame = -1;
            *out_time = -1;
            break;
        }
        f = FUN_060b9a62() + *(u32 *)(sub + 144);
        *out_frame = (s32)f;
        d = *(u32 *)(sub + 124);
        m = *(u32 *)(info + 56);
        rem_f = f % d;
        rem_m = m % d;
        t = (f / d) * m + rem_f * (m / d) + (rem_f * rem_m) / d;
        *out_time = (s32)t;
        break;
    default:
        break;
    }
}
