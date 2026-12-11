/* Translation unit tu_0600c024 (0x0600C024..0x0600C128, 260 bytes)
 *
 * Sprite screen-space projection / Z-priority sorting and sub-object getters,
 * sharing the literal pool at 0x0600C110..0x0600C128.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0600c100 (8B): MATCHING (byte-identical + exact pool word 0x00AC).
 *   - FUN_0600c108 (8B): MATCHING (byte-identical + exact pool word 0x00AC).
 *   - FUN_0600c024 (56B) and FUN_0600c05c (164B): DECOMPILED.
 */
#include "sh2.h"

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
} Sub_0600c024;

typedef struct {
    u8  pad0[12];
    s32 f0c;             /* +0x0C (12) */
    u8  pad1[60];
    s8  f4c;             /* +0x4C (76) */
    u8  pad2[56];
    u8  f85;             /* +0x85 (133) */
    s16 f86;             /* +0x86 (134) */
    s32 f88;             /* +0x88 (136) */
    u8  pad3[1];
    s8  f8d;             /* +0x8D (141) */
    u8  pad4[30];
    Sub_0600c024 *fac;   /* +0xAC (172) */
} Obj_0600c024;

#define CALL_0600BFD6 ((void (*)(s32 *, s32 *, s32, s32, s32))0x0600BFD6)

/* ROM 0x0600C024 */
// @func 0x0600C024 DECOMPILED
void FUN_0600c024(s16 *out_x, s16 *out_y, s32 a, s32 b, s32 c)
{
    s32 x, y;

    CALL_0600BFD6(&x, &y, a, b, c);
    *out_x = (s16)((x + 0x8000) >> 16);
    *out_y = (s16)((y + 0x8000) >> 16);
}

/* ROM 0x0600C05C */
// @func 0x0600C05C DECOMPILED
s32 FUN_0600c05c(Obj_0600c024 *o)
{
    s8 layer = o->f4c;
    u8 mode;
    s32 y;

    if (o->f8d != 0) {
        if (layer == 1)
            return 479;
        return 1;
    }
    mode = o->f85;
    if (mode == 2) {
        if (layer == 1)
            return 480;
        return 0;
    }
    if (mode == 1) {
        if (layer == 1)
            return 959;
        return 479;
    }
    y = o->f88;
    if (y != 0)
        return y;
    y = (s16)((o->f0c - *(s32 *)0x060A145C + 0x8000) >> 16) + 128 + o->f86;
    if (y < 0) {
        if (layer == 1)
            return 480;
        return 0;
    }
    if (y > 479) {
        if (layer == 1)
            return 959;
        return 479;
    }
    if (layer == 1)
        y += 480;
    return y;
}

/* ROM 0x0600C100 */
// @func 0x0600C100 MATCHING
u32 FUN_0600c100(Obj_0600c024 *o)
{
    return o->fac->f14;
}

/* ROM 0x0600C108 */
// @func 0x0600C108 DECOMPILED
u32 FUN_0600c108(Obj_0600c024 *o)
{
    return o->fac->f18;
}
