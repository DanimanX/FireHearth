/* ROM 0x06051A40 */
// @func 0x06051A40 DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u32 ptr, u32 anim);
extern s32 FUN_0600c32a(u32 obj);
extern void FUN_0600b07c(u32 ptr, s32 a, s32 b, u32 c, u32 d);

/* Homing movement step for an entity: decrements timer at +0xEC, transitions
 * to state 3 when it expires, otherwise steers angle +0xEE by +/-0x0100
 * toward FUN_0600c32a(obj), advances 16.16 position (+28, +32) using the
 * trig table at 0x06056AF0, and updates its facing animation. */
void FUN_06051a40(u32 obj)
{
    s16 timer;
    s32 target_ang;
    s16 diff;
    u16 ang;
    u16 cos_ang;
    s32 dir_idx;
    u32 anim;
    const s32 *sin_tbl;

    if ((*(u16 *)(obj + 0x82) & 1) == 0) {
        return;
    }

    timer = (s16)(*(s16 *)(obj + 0xEC) - 1);
    *(s16 *)(obj + 0xEC) = timer;
    if (timer < 0) {
        *(s8 *)(obj + 12) = 3;
        *(s16 *)(obj + 0xEC) = 64;
        FUN_0600b006(obj + 20, 0x06082F78);
        return;
    }

    target_ang = FUN_0600c32a(obj);
    diff = (s16)(target_ang - (s32)(*(s16 *)(obj + 0xEE)));
    if (diff >= 0) {
        *(s16 *)(obj + 0xEE) = (s16)(*(s16 *)(obj + 0xEE) + 0x0100);
    } else {
        *(s16 *)(obj + 0xEE) = (s16)(*(s16 *)(obj + 0xEE) - 0x0100);
    }

    dir_idx = (s32)((((u32)(*(u16 *)(obj + 0xEE)) + 0x1000) & 0xE000) >> 13);
    *(s8 *)(obj + 24) = *(s8 *)(0x06058160 + dir_idx);

    sin_tbl = (const s32 *)0x06056AF0;
    ang = *(u16 *)(obj + 0xEE);
    *(s32 *)(obj + 28) += sin_tbl[ang >> 6] << 1;

    cos_ang = (u16)(0x4000 - (s16)ang);
    *(s32 *)(obj + 32) -= sin_tbl[cos_ang >> 6] << 1;

    anim = *(u32 *)(0x06083028 + ((u32)(*(u8 *)(obj + 24)) << 2));
    FUN_0600b07c(obj + 20, 0x0200, 0, anim, anim);
}
