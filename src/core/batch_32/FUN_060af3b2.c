/* ROM 0x060AF3B2 */
// @func 0x060AF3B2 DECOMPILED
#include "sh2.h"

#define G_060C551C (*(u16 *)0x060C551C)
#define G_060C551E (*(u16 *)0x060C551E)
#define G_060C5520 (*(u16 *)0x060C5520)
#define G_060C5522 (*(u16 *)0x060C5522)
#define G_060C5524 (*(u16 *)0x060C5524)
#define G_25D00006 (*(u16 *)0x25D00006)
#define G_060C5526 (*(u16 *)0x060C5526)
#define G_060C3BD0 (*(u16 *)0x060C3BD0)
#define G_060C5518 (*(u16 *)0x060C5518)
#define G_25D00008 (*(u16 *)0x25D00008)
#define G_25D0000A (*(u16 *)0x25D0000A)
#define G_060C551A (*(u16 *)0x060C551A)

void FUN_060af3b2(u16 param_r4, u16 param_r5, u16 param_r6, u16 param_r7)
{
    u16 saved_r14;
    u16 param_r14;
    u16 flag_at_5526;
    u16 flag_at_3BD0;
    u16 temp;

    saved_r14 = G_060C551C;
    param_r14 = param_r4;
    G_060C551C = param_r4;
    G_060C551E = param_r5;
    G_060C5520 = param_r6;
    G_060C5522 = param_r7;
    G_060C5524 = param_r14;
    G_25D00006 = param_r4;

    flag_at_5526 = G_060C5526;
    temp = param_r5;
    if (flag_at_5526) {
        temp = (u16)(temp >> 2);
        temp = (u16)(temp >> 2);
    } else {
        temp = (u16)(temp >> 2);
        temp = (u16)(temp >> 2);
        temp = (u16)(temp >> 1);
    }

    flag_at_3BD0 = G_060C3BD0;
    if (flag_at_3BD0) {
        temp = (u16)(temp >> 1);
    }

    temp = (u16)(temp << 8);
    temp = (u16)(temp << 1);
    temp = (u16)(temp + param_r6);
    G_060C5518 = temp;
    temp = G_060C5518;
    G_25D00008 = temp;

    flag_at_5526 = G_060C5526;
    param_r7 = (u16)(param_r7 + 1);
    temp = param_r7;
    if (flag_at_5526) {
        temp = (u16)(temp >> 2);
        temp = (u16)(temp >> 2);
    } else {
        temp = (u16)(temp >> 2);
        temp = (u16)(temp >> 2);
        temp = (u16)(temp >> 1);
    }

    flag_at_3BD0 = G_060C3BD0;
    if (flag_at_3BD0) {
        param_r14 = (u16)(param_r14 >> 1);
    }

    temp = param_r7;
    temp = (u16)(temp << 8);
    temp = (u16)(temp << 1);
    temp = (u16)(temp + param_r14);
    G_060C551A = temp;
    temp = G_060C551A;
    G_25D0000A = temp;

    G_060C551C = saved_r14;
}
