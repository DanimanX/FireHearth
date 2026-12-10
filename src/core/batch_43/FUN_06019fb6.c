/* ROM 0x06019FB6 */
// @func 0x06019FB6 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b1b94(s32 a, s32 b);

void FUN_06019fb6(u8 *obj)
{
    u8 *other;
    s32 val;
    s32 speed;
    s8 type;
    s32 *sin_tbl;
    u16 angle;
    u32 idx;

    if (*(s32 *)(obj + 0x0114) < 32) {
        other = *(u8 **)0x060A481C;
        val = *(s32 *)(other + 0x0100);
        *(s32 *)(obj + 0x0100) = (val < 0) ? -val : val;
        val = *(s32 *)(other + 0x0104);
        *(s32 *)(obj + 0x0104) = (val < 0) ? -val : val;
        return;
    }

    type = *(s8 *)(obj + 12);
    switch (type) {
    case 3:
        speed = 0x00030000;
        break;
    case 4:
    case 5:
    case 6:
        if (*(s8 *)(obj + 13) == 3) {
            speed = 0x00030000;
        } else {
            speed = 0x00020000;
        }
        break;
    case 8:
        speed = 0;
        break;
    default:
        speed = 0x00020000;
        break;
    }

    if (*(s8 *)0x0609AB0B != 0 && type != 16) {
        speed = 0x00040000;
    }

    sin_tbl = (s32 *)0x06056AF0;

    angle = *(u16 *)(obj + 0x011A);
    idx = ((u32)angle) >> 6;
    val = FUN_060b1b94(sin_tbl[idx], speed);
    *(s32 *)(obj + 0x0100) = (val < 0) ? -val : val;

    angle = (u16)(0x4000 - *(u16 *)(obj + 0x011A));
    idx = ((u32)angle) >> 6;
    val = FUN_060b1b94(-sin_tbl[idx], speed);
    *(s32 *)(obj + 0x0104) = (val < 0) ? -val : val;
}
