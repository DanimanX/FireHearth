/* ROM 0x0600B0A8 */
// @func 0x0600B0A8 DECOMPILED
#include "sh2.h"

extern void FUN_0600bf50(s16 *out_x, s16 *out_y, u8 *pos);
extern s16  FUN_0600b2ac(s16 origin, s16 off, s32 scale);
extern s16  FUN_0600b302(s16 size, s32 scale);

s32 FUN_0600b0a8(u8 *a, u8 *b)
{
    s16 id;
    s16 ax;
    s16 ay;
    s16 bx;
    s16 by;
    s32 a_sx;
    s32 a_sy;
    s32 b_sx;
    s32 b_sy;
    s16 *box_a;
    s16 *box_b;
    s16 ax0;
    s16 ax1;
    s16 ay0;
    s16 ay1;
    s16 bx0;
    s16 bx1;
    s16 by0;
    s16 by1;

    id = *(s16 *)a;
    if (*(s16 *)(a + 72) == 4 &&
        (id == 201 || id == 202 || id == 211 || id == 212 || id == 221)) {
        if (*(s8 *)0x060A1451 != 0 && *(s8 *)(a + 76) != *(s8 *)(b + 76)) {
            return 0;
        }
    } else {
        if (*(s8 *)0x060A1450 != 0 && *(s8 *)(a + 76) != *(s8 *)(b + 76)) {
            return 0;
        }
    }

    FUN_0600bf50(&ax, &ay, a + 8);
    FUN_0600bf50(&bx, &by, b + 8);

    a_sx = ((*(u16 *)(a + 108) & 0x0040U) != 0) ? *(s32 *)(a + 156) : 0;
    a_sy = ((*(u16 *)(a + 108) & 0x0040U) != 0) ? *(s32 *)(a + 160) : 0;

    box_a = *(s16 **)(a + 80);
    while (box_a != (s16 *)0 && box_a[1] != 0) {
        ax0 = (s16)(ax + FUN_0600b2ac(*(s16 *)(a + 152), box_a[0], a_sx));
        ax1 = (s16)(ax0 + FUN_0600b302(box_a[1], a_sx) + 1);
        ay0 = (s16)(ay + FUN_0600b2ac(*(s16 *)(a + 154), box_a[2], a_sy));
        ay1 = (s16)(ay0 + FUN_0600b302(box_a[3], a_sy) + 1);

        box_b = *(s16 **)(b + 84);
        while (box_b != (s16 *)0 && box_b[1] != 0) {
            b_sx = ((*(u16 *)(b + 108) & 0x0040U) != 0) ? *(s32 *)(b + 156) : 0;
            b_sy = ((*(u16 *)(b + 108) & 0x0040U) != 0) ? *(s32 *)(b + 160) : 0;

            bx0 = (s16)(bx + FUN_0600b2ac(*(s16 *)(b + 152), box_b[0], b_sx));
            bx1 = (s16)(bx0 + FUN_0600b302(box_b[1], b_sx) + 1);
            by0 = (s16)(by + FUN_0600b2ac(*(s16 *)(b + 154), box_b[2], b_sy));
            by1 = (s16)(by0 + FUN_0600b302(box_b[3], b_sy) + 1);

            if (bx1 >= ax0 && ax1 >= bx0 && by1 >= ay0 && ay1 >= by0) {
                return 1;
            }
            box_b += 4;
        }
        box_a += 4;
    }

    return 0;
}
