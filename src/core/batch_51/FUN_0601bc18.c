/* ROM 0x0601BC18 */
// @func 0x0601BC18 DECOMPILED
#include "sh2.h"

extern s32 FUN_060b1b94(s32 a, s32 b);
extern s32 FUN_0600b2ac(s32 base, s32 offset, s32 scale);
extern s32 FUN_0600b302(s32 size, s32 scale);

static s32 check_box_overlap_0601bc68(u8 *obj, s16 *box, s8 dir)
{
    s16 obj_x;
    s16 obj_y;
    s16 bx0;
    s16 by0;
    s16 bw;
    s16 bh;
    s16 a_x1;
    s16 a_x2;
    s16 a_y1;
    s16 a_y2;
    u8 *cur;

    a_x1 = 0;
    a_x2 = 0;
    a_y1 = 0;
    a_y2 = 0;

    if (box != (s16 *)0) {
        obj_x = (s16)((*(s32 *)(obj + 28) + 0x8000) >> 16);
        obj_y = (s16)((*(s32 *)(obj + 32) + 0x8000) >> 16);

        if ((*(u16 *)(obj + 0x80) & 0x40) != 0) {
            bx0 = (s16)((FUN_060b1b94((s32)box[0] << 16, *(s32 *)(obj + 0xB0)) + 0x8000) >> 16);
            by0 = (s16)((FUN_060b1b94((s32)box[2] << 16, *(s32 *)(obj + 0xB4)) + 0x8000) >> 16);
            bw = (s16)((FUN_060b1b94((s32)box[1] << 16, *(s32 *)(obj + 0xB0)) + 0x8000) >> 16);
            bh = (s16)((FUN_060b1b94((s32)box[3] << 16, *(s32 *)(obj + 0xB4)) + 0x8000) >> 16);
        } else {
            bx0 = box[0];
            by0 = box[2];
            bw = box[1];
            bh = box[3];
        }

        a_x1 = (s16)(obj_x + bx0);
        a_x2 = (s16)(a_x1 + bw);
        a_y1 = (s16)(obj_y + by0);
        a_y2 = (s16)(a_y1 + bh);
    }

    *(u32 *)0x060A485C = 0;
    cur = *(u8 **)(0x060A13A4 + 4);

    for (;;) {
        s32 scale_x;
        s32 scale_y;
        s16 *hit;
        s8 list_idx;
        s32 list_off;

        cur = *(u8 **)(cur + 4);
        list_idx = *(s8 *)(cur + 15);
        list_off = (s32)(s8)(list_idx * 20);
        if (cur == *(u8 **)(0x060A136C + list_off)) {
            break;
        }

        if ((*(u16 *)(cur + 0x82) & 2) == 0) {
            continue;
        }
        if (*(s8 *)0x060A1450 != 0 && *(s8 *)(obj + 96) != *(s8 *)(cur + 96)) {
            continue;
        }

        if ((*(u16 *)(cur + 0x80) & 0x40) != 0) {
            scale_x = *(s32 *)(cur + 0xB0);
            scale_y = *(s32 *)(cur + 0xB4);
        } else {
            scale_x = 0;
            scale_y = 0;
        }

        *(s8 *)(cur + 98) = -1;

        if (box == (s16 *)0) {
            continue;
        }
        if (*(s16 *)(cur + 92) != 64) {
            continue;
        }

        hit = *(s16 **)(cur + 104);
        while (hit != (s16 *)0 && hit[1] != 0) {
            s16 b_x1;
            s16 b_x2;
            s16 b_y1;
            s16 b_y2;

            b_x1 = (s16)((*(s32 *)(cur + 28) + 0x8000) >> 16);
            b_x1 = (s16)(b_x1 + FUN_0600b2ac(*(s16 *)(cur + 0xAC), hit[0], scale_x));
            b_x2 = (s16)(b_x1 + FUN_0600b302(hit[1], scale_x));

            b_y1 = (s16)((*(s32 *)(cur + 32) + 0x8000) >> 16);
            b_y1 = (s16)(b_y1 + FUN_0600b2ac(*(s16 *)(cur + 0xAE), hit[2], scale_y));
            b_y2 = (s16)(b_y1 + FUN_0600b302(hit[3], scale_y));

            if (b_x2 >= a_x1 && a_x2 >= b_x1 && b_y2 >= a_y1 && a_y2 >= b_y1) {
                s16 ov_x1;
                s16 ov_x2;
                s16 ov_y1;
                s16 ov_y2;
                s32 result;

                ov_x1 = -1;
                ov_x2 = -1;
                ov_y1 = -1;
                ov_y2 = -1;

                if (b_x1 <= a_x1) {
                    ov_x1 = (s16)(b_x2 - a_x1);
                }
                if (a_x2 <= b_x2) {
                    ov_x2 = (s16)(a_x2 - b_x1);
                }
                if (b_y1 <= a_y1) {
                    ov_y1 = (s16)(b_y2 - a_y1);
                }
                if (a_y2 <= b_y2) {
                    ov_y2 = (s16)(a_y2 - b_y1);
                }

                result = 0;
                if (dir == 0 || dir == 1) {
                    if (ov_x2 > 0 && ov_x1 > 0) {
                        result = 1;
                    }
                } else if (dir == 2 || dir == 3) {
                    if (ov_y1 > 0 && ov_y2 > 0) {
                        result = 1;
                    }
                }

                if (result != 0) {
                    *(u8 **)0x060A485C = cur;
                    *(s8 *)(cur + 98) = *(s8 *)(obj + 0xFB);
                }
                return result;
            }

            hit += 4;
        }
    }

    return 0;
}

s32 FUN_0601bc18(u8 *obj)
{
    s32 vx;
    s32 vy;
    s16 *table;

    vx = *(s32 *)(obj + 40);
    if (vx != 0 && *(s32 *)(obj + 44) != 0) {
        return check_box_overlap_0601bc68(obj, (s16 *)0, -1);
    }

    vy = *(s32 *)(obj + 44);
    table = (s16 *)0x0605DC24;

    if (vy < 0) {
        return check_box_overlap_0601bc68(obj, table, 0);
    }
    if (vy > 0) {
        return check_box_overlap_0601bc68(obj, table + 4, 1);
    }
    if (vx > 0) {
        return check_box_overlap_0601bc68(obj, table + 8, 2);
    }
    if (vx < 0) {
        return check_box_overlap_0601bc68(obj, table + 12, 3);
    }

    return 0;
}
