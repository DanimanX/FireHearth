/* ROM 0x06043650 */
// @func 0x06043650 DECOMPILED
#include "sh2.h"

extern s8 FUN_0600c4d8(u8 *obj, s16 param, s16 offset);

void FUN_06043650(u8 *obj)
{
    u8 *player;
    s32 px;
    s32 py;
    s32 ox;
    s32 oy;
    s32 dx;
    s32 dy;
    u8 dir;
    s16 param;
    s32 diff;
    s32 pos;

    player = *(u8 **)0x060A481C;
    px = *(s32 *)(player + 28);
    py = *(s32 *)(player + 32);
    dir = *(u8 *)(obj + 24);
    param = *(s16 *)(0x06058150U + ((u32)dir << 1));

    oy = *(s32 *)(obj + 32);
    ox = *(s32 *)(obj + 28);
    dy = py - oy;
    dx = px - ox;

    switch (dir) {
    case 0:
        if (py < oy) {
            diff = (px - ox < 0) ? (ox - px) : (px - ox);
            if (diff < 0x00100000) {
                *(s8 *)(obj + 0xF6) = 1;
                pos = dy + 0x00008000;
                do {
                    pos += 0x00100000;
                    if (FUN_0600c4d8(obj, param, (s16)(pos >> 16)) != 0) {
                        *(s8 *)(obj + 0xF6) = 0;
                        return;
                    }
                } while (pos < 0x00008000);
            }
        }
        break;

    case 1:
        if (py > oy) {
            diff = (px - ox < 0) ? (ox - px) : (px - ox);
            if (diff < 0x00100000) {
                *(s8 *)(obj + 0xF6) = 1;
                pos = dy + 0x00008000;
                do {
                    pos -= 0x00100000;
                    if (FUN_0600c4d8(obj, param, (s16)(pos >> 16)) != 0) {
                        *(s8 *)(obj + 0xF6) = 0;
                        return;
                    }
                } while (pos > 0x00008000);
            }
        }
        break;

    case 2:
        if (px > ox) {
            diff = (py - oy < 0) ? (oy - py) : (py - oy);
            if (diff < 0x00100000) {
                *(s8 *)(obj + 0xF6) = 1;
                pos = dx + 0x00008000;
                do {
                    pos -= 0x00100000;
                    if (FUN_0600c4d8(obj, param, (s16)(pos >> 16)) != 0) {
                        *(s8 *)(obj + 0xF6) = 0;
                        return;
                    }
                } while (pos > 0x00008000);
            }
        }
        break;

    case 3:
        if (px < ox) {
            diff = (py - oy < 0) ? (oy - py) : (py - oy);
            if (diff < 0x00100000) {
                *(s8 *)(obj + 0xF6) = 1;
                pos = dx + 0x00008000;
                do {
                    pos += 0x00100000;
                    if (FUN_0600c4d8(obj, param, (s16)(pos >> 16)) != 0) {
                        *(s8 *)(obj + 0xF6) = 0;
                        return;
                    }
                } while (pos < 0x00008000);
            }
        }
        break;

    default:
        break;
    }
}
