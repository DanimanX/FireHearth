/* Translation unit tu_0601ba90 (0x0601BA90..0x0601BBE8, 344 bytes)
 *
 * Coordinate projection helpers, table lookup, and velocity/position clamping
 * sharing a literal pool embedded at 0x0601BBC2..0x0601BBDC inside FUN_0601bbb8.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_0601bb9e (26B) and FUN_0601bbb8 (22B, including the embedded pool
 *     prefix) are byte-identical (MATCHING).
 *   - FUN_0601baf2 (32B) matches 100% of instructions (CLOSE), differing only
 *     in the relative `bsr` offset to FUN_0601ba90 because SHC 5.0r32 fills
 *     the `jsr`/`bsr` delay slots in FUN_0601ba90 and FUN_0601bac0 (-2B each).
 *   - FUN_0601ba90 (92%), FUN_0601bac0 (92%), FUN_0601bb12 (92%), and
 *     FUN_0601bb44 (66%) are PARTIAL with 0 DIFFERS.
 */
#include "sh2.h"

extern void FUN_0600bfd6(void);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3_0601ba90;

typedef struct {
    u8  pad0[40];
    s32 f28;
    s32 f2c;
    u8  pad1[34];
    s16 f52;
    u8  pad2[16];
    u32 f64;
    u8  pad3[147];
    s8  ffb;
} Actor_0601bb44;

#define G_060A1458 (*(Vec3_0601ba90 *)0x060A1458)
#define T_MIN_0601BB44(i) (*(u16 *)(0x0605C738 + ((i) << 2)))
#define T_MAX_0601BB44(i) (*(u16 *)(0x0605C73A + ((i) << 2)))
#define T_PTR_0601BB44(i) (*(u32 **)(0x0605C744 + ((i) << 2)))

#define CALL_0600BFD6 ((void (*)(s32 *, s32 *, s32, s32, s32))(void *)FUN_0600bfd6)

/* ROM 0x0601BA90 */
// @func 0x0601BA90 DECOMPILED
void FUN_0601ba90(s32 *out_x, s32 *out_y, Vec3_0601ba90 *v)
{
    s32 dx = v->x - G_060A1458.x;
    s32 dy = v->y - G_060A1458.y;

    CALL_0600BFD6(out_x, out_y, dx, dy, v->z);
}

/* ROM 0x0601BAC0 */
// @func 0x0601BAC0 DECOMPILED
void FUN_0601bac0(s16 *out_x, s16 *out_y, Vec3_0601ba90 *v)
{
    s32 fx, fy;

    FUN_0601ba90(&fx, &fy, v);
    *out_x = (s16)((fx + 0x8000) >> 16);
    *out_y = (s16)((fy + 0x8000) >> 16);
}

/* ROM 0x0601BAF2 */
// @func 0x0601BAF2 DECOMPILED
void FUN_0601baf2(s32 *out_x, s32 *out_y, Vec3_0601ba90 *v)
{
    s32 saved = v->z;

    v->z = 0;
    FUN_0601ba90(out_x, out_y, v);
    v->z = saved;
}

/* ROM 0x0601BB12 */
// @func 0x0601BB12 DECOMPILED
void FUN_0601bb12(s16 *out_x, s16 *out_y, Vec3_0601ba90 *v)
{
    s32 fx, fy;

    FUN_0601baf2(&fx, &fy, v);
    *out_x = (s16)((fx + 0x8000) >> 16);
    *out_y = (s16)((fy + 0x8000) >> 16);
}

/* ROM 0x0601BB44 */
// @func 0x0601BB44 DECOMPILED
void FUN_0601bb44(Actor_0601bb44 *o)
{
    s8 idx = o->ffb;
    volatile s16 val;
    s16 v;

    if (idx == 2)
        return;

    val = o->f52;
    v = val;
    if (v >= 0) {
        if ((s32)T_MIN_0601BB44(idx) > (s32)v || (s32)v > (s32)T_MAX_0601BB44(idx)) {
            o->f64 = 0;
            return;
        }
    }
    o->f64 = T_PTR_0601BB44(idx)[(s16)(val - T_MIN_0601BB44(idx))];
}

/* ROM 0x0601BB9E */
// @func 0x0601BB9E MATCHING
void FUN_0601bb9e(u8 *o)
{
    s32 v = *(volatile s32 *)(o + 44);

    if (v < 0) {
        *(volatile s32 *)(o + 40) = -v;
    } else {
        s32 w = *(volatile s32 *)(o + 40);

        if (w < 0)
            *(volatile s32 *)(o + 44) = -w;
    }
}

/* ROM 0x0601BBB8 */
// @func 0x0601BBB8 MATCHING
void FUN_0601bbb8(u8 *o)
{
    s32 v = *(volatile s32 *)(o + 44);

    if (v < 0) {
        *(volatile s32 *)(o + 40) = v;
    } else {
        s32 w = *(volatile s32 *)(o + 40);

        if (w > 0)
            *(volatile s32 *)(o + 44) = w;
    }
}
