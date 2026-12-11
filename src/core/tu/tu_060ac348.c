/* Translation unit tu_060ac348 (0x060AC348..0x060AC6CC, 900 bytes) */
#include "sh2.h"

#define G_060C351C (*(u32 *)0x060C351C)
#define G_060C269C (*(u32 *)0x060C269C)
#define G_060C54D4 (*(u32 *)0x060C54D4)
#define G_060C270C (*(u32 *)0x060C270C)
#define G_060C34E8 (*(u32 *)0x060C34E8)
#define G_060C34F0 (*(u32 *)0x060C34F0)
#define G_060C3514 (*(u32 *)0x060C3514)
#define G_060C278C (*(u32 *)0x060C278C)
#define G_060C34EC (*(u32 *)0x060C34EC)
#define G_060C34F4 (*(u32 *)0x060C34F4)
#define G_060C3518 (*(u32 *)0x060C3518)

extern void FUN_060b656c(s32 angle_xy, s32 angle_z, s32 arg2);

/* @func 0x060AC348 DECOMPILED */
void FUN_060ac348(s32 arg_r4, s32 arg_r5, s32 arg_r6)
{
    s32 *base_a = (s32 *)&G_060C351C;
    s32 *base_b = (s32 *)&G_060C269C;

    switch (G_060C54D4) {
    case 1:
        ((s32 *)&G_060C270C)[17] = arg_r4;
        ((s32 *)&G_060C270C)[18] = arg_r5;
        if (G_060C34E8 && (!G_060C34F0 || !G_060C3514)) {
            base_a[0] = arg_r6;
        } else {
            base_a[0] = 0;
        }
        if (base_a[0] != 0) {
            FUN_060b656c(0, 0, 0);
        }
        break;
    case 2:
        ((s32 *)&G_060C278C)[17] = arg_r4;
        ((s32 *)&G_060C278C)[18] = arg_r5;
        if (G_060C34EC && (!G_060C34F4 || !G_060C3518)) {
            base_a[1] = arg_r6;
        } else {
            base_a[1] = 0;
        }
        if (base_a[1] != 0) {
            FUN_060b656c(0, 0, 0);
        }
        break;
    case 4:
        base_b[0] = arg_r4;
        base_b[1] = arg_r5;
        break;
    case 8:
        base_b[4] = arg_r4;
        base_b[5] = arg_r5;
        break;
    case 16:
        ((u16 *)base_b)[16] = (u16)(s16)(arg_r4 >> 16);
        ((u16 *)base_b)[17] = (u16)(s16)(arg_r5 >> 16);
        break;
    case 32:
        ((u16 *)base_b)[18] = (u16)(s16)(arg_r4 >> 16);
        ((u16 *)base_b)[19] = (u16)(s16)(arg_r5 >> 16);
        break;
    }
}

/* @func 0x060AC44E DECOMPILED */
void FUN_060ac44e(s32 dx, s32 dy, s32 dz)
{
    s32 *base_a = (s32 *)&G_060C351C;
    s32 *base_b = (s32 *)&G_060C269C;

    switch (G_060C54D4) {
    case 1:
        ((s32 *)&G_060C270C)[17] += dx;
        ((s32 *)&G_060C270C)[18] += dy;
        if (G_060C34E8 && (!G_060C34F0 || !G_060C3514)) {
            base_a[0] += dz;
        } else {
            base_a[0] = 0;
        }
        if (base_a[0] != 0) {
            FUN_060b656c(0, 0, 0);
        }
        break;
    case 2:
        ((s32 *)&G_060C278C)[17] += dx;
        ((s32 *)&G_060C278C)[18] += dy;
        if (G_060C34EC && (!G_060C34F4 || !G_060C3518)) {
            base_a[1] += dz;
        } else {
            base_a[1] = 0;
        }
        if (base_a[1] != 0) {
            FUN_060b656c(0, 0, 0);
        }
        break;
    case 4:
        base_b[0] += dx;
        base_b[1] += dy;
        break;
    case 8:
        base_b[4] += dx;
        base_b[5] += dy;
        break;
    case 16:
        ((s16 *)base_b)[16] += (s16)(dx >> 16);
        ((s16 *)base_b)[17] += (s16)(dy >> 16);
        break;
    case 32:
        ((s16 *)base_b)[18] += (s16)(dx >> 16);
        ((s16 *)base_b)[19] += (s16)(dy >> 16);
        break;
    }
}
