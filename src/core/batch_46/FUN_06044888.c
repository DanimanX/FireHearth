/* ROM 0x06044888 */
// @func 0x06044888 DECOMPILED
#include "sh2.h"

extern s8 FUN_0600c4d8(u8 *ent, s16 param, s16 dist);

#define G_060A481C (*(volatile u32 *)0x060A481C)
#define G_06058150 ((const s16 *)0x06058150)

void FUN_06044888(u8 *ent)
{
    u8 *target;
    s32 px;
    s32 py;
    s32 ex;
    s32 ey;
    s32 dx;
    s32 dy;
    s32 abs_d;
    s32 pos;
    u8 dir;
    s16 table_val;

    target = (u8 *)G_060A481C;
    dir = *(u8 *)(ent + 24);
    px = *(s32 *)(target + 28);
    py = *(s32 *)(target + 32);
    table_val = G_06058150[dir];

    ey = *(s32 *)(ent + 32);
    ex = *(s32 *)(ent + 28);
    dy = py - ey;
    dx = px - ex;

    if (dir == 0) {
        if (py >= ey) {
            return;
        }
        abs_d = (px - ex >= 0) ? (px - ex) : (ex - px);
        if (abs_d >= 0x00100000) {
            return;
        }
        *(u8 *)(ent + 0xFE) = 1;
        pos = dy + 0x00008000;
        do {
            pos += 0x00100000;
            if (FUN_0600c4d8(ent, table_val, (s16)((u32)pos >> 16)) != 0) {
                *(u8 *)(ent + 0xFE) = 0;
                return;
            }
        } while (pos < 0x00008000);
    } else if (dir == 1) {
        if (py <= ey) {
            return;
        }
        abs_d = (px - ex >= 0) ? (px - ex) : (ex - px);
        if (abs_d >= 0x00100000) {
            return;
        }
        *(u8 *)(ent + 0xFE) = 1;
        pos = dy + 0x00008000;
        do {
            pos -= 0x00100000;
            if (FUN_0600c4d8(ent, table_val, (s16)((u32)pos >> 16)) != 0) {
                *(u8 *)(ent + 0xFE) = 0;
                return;
            }
        } while (pos > 0x00008000);
    } else if (dir == 2) {
        if (px <= ex) {
            return;
        }
        abs_d = (py - ey >= 0) ? (py - ey) : (ey - py);
        if (abs_d >= 0x00100000) {
            return;
        }
        *(u8 *)(ent + 0xFE) = 1;
        pos = dx + 0x00008000;
        do {
            pos -= 0x00100000;
            if (FUN_0600c4d8(ent, table_val, (s16)((u32)pos >> 16)) != 0) {
                *(u8 *)(ent + 0xFE) = 0;
                return;
            }
        } while (pos > 0x00008000);
    } else if (dir == 3) {
        if (px >= ex) {
            return;
        }
        abs_d = (py - ey >= 0) ? (py - ey) : (ey - py);
        if (abs_d >= 0x00100000) {
            return;
        }
        *(u8 *)(ent + 0xFE) = 1;
        pos = dx + 0x00008000;
        do {
            pos += 0x00100000;
            if (FUN_0600c4d8(ent, table_val, (s16)((u32)pos >> 16)) != 0) {
                *(u8 *)(ent + 0xFE) = 0;
                return;
            }
        } while (pos < 0x00008000);
    }
}
