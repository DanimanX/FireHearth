/* ROM 0x0601BF1C */
// @func 0x0601BF1C DECOMPILED
#include "sh2.h"

extern s32 FUN_060b1b94(s32 a, s32 b);
extern s32 FUN_0600b2ac(s32 base, s32 offset, s32 scale);
extern s32 FUN_0600b302(s32 size, s32 scale);
extern u32 FUN_0601c2b8(u8 *obj, s32 obj_x, s32 obj_y,
                        s32 a_x1, s32 a_y1, s32 a_x2, s32 a_y2,
                        s32 b_x1, s32 b_y1, s32 b_x2, s32 b_y2);

static u32 check_list_collision_0601bf1c(u8 *obj, u32 list_head_addr,
                                         s16 obj_x, s16 obj_y,
                                         s16 a_x1, s16 a_y1, s16 a_x2, s16 a_y2)
{
    u32 flags;
    u8 *cur;

    flags = 0;
    cur = *(u8 **)(list_head_addr + 4);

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
                *(u8 **)(cur + 112) = obj;
                if (*(s16 *)(cur + 92) != 16) {
                    flags |= FUN_0601c2b8(obj, obj_x, obj_y,
                                          a_x1, a_y1, a_x2, a_y2,
                                          b_x1, b_y1, b_x2, b_y2);
                }
            }

            hit += 4;
        }
    }

    return flags;
}

u32 FUN_0601bf1c(u8 *obj, s16 *box)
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
    u32 flags;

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

    flags = check_list_collision_0601bf1c(obj, 0x060A13A4,
                                          obj_x, obj_y,
                                          a_x1, a_y1, a_x2, a_y2);
    flags |= check_list_collision_0601bf1c(obj, 0x060A1390,
                                           obj_x, obj_y,
                                           a_x1, a_y1, a_x2, a_y2);
    return flags;
}
