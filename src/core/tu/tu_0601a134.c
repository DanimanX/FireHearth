/* Translation unit tu_0601a134 (0x0601A134..0x0601A364, 560 bytes) */
#include "sh2.h"

typedef struct {
    s16 x;
    s16 y;
} XyInt_0601a29c;

extern s32 FUN_060b1b94(s32 a, s32 b);
extern void FUN_06017db2(s32 a, s8 *dir_out, u8 *mag_out);
extern void FUN_0600d01c(s32 *dx, s32 *dy, s32 dir, s32 flag1, s32 flag2);
extern void FUN_060b03a4(s32 a0, s32 a1, s32 a2, XyInt_0601a29c *pts, u32 a4);

#define G_0609AB0B (*(s8  *)0x0609AB0B)
#define G_0609AB30 (*(s32 *)0x0609AB30)
#define G_060A48C1 (*(u8  *)0x060A48C1)
#define G_060A1453 (*(u8  *)0x060A1453)

/* @func 0x0601A134 DECOMPILED */
void FUN_0601a134(u8 *ent)
{
    s32 dy;
    s32 dx;
    s8 dir;
    u8 mag;
    s8 type;
    s32 old_v;
    s32 new_v;
    s32 abs_v;
    s32 max_v;

    type = *(s8 *)(ent + 12);
    if (type == 10 || type == 11 || type == 12) {
        return;
    }

    if (*(s8 *)(ent + 0x11D) == 0) {
        *(s32 *)(ent + 48) += *(s32 *)(ent + 60);

        old_v = *(s32 *)(ent + 40);
        new_v = old_v + *(s32 *)(ent + 52);
        *(s32 *)(ent + 40) = new_v;
        if (FUN_060b1b94(old_v, new_v) < 0) {
            *(s32 *)(ent + 40) = 0;
        }

        old_v = *(s32 *)(ent + 44);
        new_v = old_v + *(s32 *)(ent + 56);
        *(s32 *)(ent + 44) = new_v;
        if (FUN_060b1b94(old_v, new_v) < 0) {
            *(s32 *)(ent + 44) = 0;
        }

        new_v = *(s32 *)(ent + 40);
        max_v = *(s32 *)(ent + 0x100);
        abs_v = (new_v >= 0) ? new_v : -new_v;
        if (abs_v > max_v) {
            if (*(s32 *)(ent + 40) <= 0) {
                max_v = -max_v;
            }
            *(s32 *)(ent + 40) = max_v;
        }

        new_v = *(s32 *)(ent + 44);
        max_v = *(s32 *)(ent + 0x104);
        abs_v = (new_v >= 0) ? new_v : -new_v;
        if (abs_v > max_v) {
            if (*(s32 *)(ent + 44) <= 0) {
                max_v = -max_v;
            }
            *(s32 *)(ent + 44) = max_v;
        }

        *(s32 *)(ent + 36) += *(s32 *)(ent + 48);
    }

    if (*(s32 *)(ent + 36) < 0) {
        *(s32 *)(ent + 36) = 0;
        *(s32 *)(ent + 48) = 0;
        *(s32 *)(ent + 60) = 0;
    }

    *(s32 *)(ent + 28) += *(s32 *)(ent + 40);
    *(s32 *)(ent + 32) += *(s32 *)(ent + 44);

    if (*(s8 *)(ent + 0x11D) != 0) {
        return;
    }
    if (G_0609AB0B == 0) {
        return;
    }

    FUN_06017db2(G_0609AB30, &dir, &mag);

    if (*(s8 *)(ent + 12) == 16 && mag != 15) {
        dy = (s32)((u32)mag << 13);
        dx = dy;
    } else {
        dy = 0x00030000;
        dx = 0x00030000;
    }

    FUN_0600d01c(&dx, &dy, (s32)dir, 1, 0);
    *(s32 *)(ent + 28) += dx;
    *(s32 *)(ent + 32) += dy;
}

/* @func 0x0601A29C DECOMPILED */
void FUN_0601a29c(void)
{
    XyInt_0601a29c pts[4];

    if (G_060A48C1 != 0) {
        pts[0].x = 272;
        pts[0].y = 10;
        pts[1].x = pts[0].x + 8;
        pts[1].y = pts[0].y;
        pts[2].x = pts[1].x;
        pts[2].y = pts[1].y + 8;
        pts[3].x = pts[0].x;
        pts[3].y = pts[2].y;
        FUN_060b03a4(0x03C1, 0x00C0, 0x53C9, pts, 0x0000FFFFUL);
    }

    if (G_060A1453 != 0) {
        pts[0].x = 280;
        pts[0].y = 10;
        pts[1].x = pts[0].x + 8;
        pts[1].y = pts[0].y;
        pts[2].x = pts[1].x;
        pts[2].y = pts[1].y + 8;
        pts[3].x = pts[0].x;
        pts[3].y = pts[2].y;
        FUN_060b03a4(0x03C1, 0x00C0, 0x53CD, pts, 0x0000FFFFUL);
    }
}
