/* ROM 0x06009908 */
// @func 0x06009908 DECOMPILED
#include "sh2.h"

extern s32 FUN_060098c4(u8 *other);
extern void FUN_0602c84c(s32 a, s32 b, s32 c);

s32 FUN_06009908(u8 *obj)
{
    s8 dmg_prev;
    u32 val120;
    u8 *other;
    s8 atk;
    s8 elem;
    s32 off;
    s8 mult;
    s16 dmg;
    s32 se;

    dmg_prev = *(s8 *)(obj + 146);
    if (*(s8 *)(obj + 16) != 0 || *(s8 *)(obj + 17) != 0) {
        return -(s32)dmg_prev;
    }

    val120 = *(u32 *)(obj + 120);
    if (*(s8 *)(obj + 137) <= 0) {
        *(u32 *)(obj + 100) = val120;
        *(u32 *)(obj + 104) = *(u32 *)(obj + 124);
        return 0;
    }

    other = *(u8 **)(obj + 112);
    if (other == 0 || (*(u16 *)(other + 92) & 7) == 0) {
        *(u32 *)(obj + 100) = val120;
        *(u32 *)(obj + 104) = *(u32 *)(obj + 124);
        return 0;
    }

    atk = *(s8 *)(other + 138);
    elem = *(s8 *)(other + 139);
    switch (elem) {
    case 1:
        off = 141;
        break;
    case 2:
        off = 142;
        break;
    case 3:
        off = 143;
        break;
    case 4:
        off = 144;
        break;
    case 5:
        off = 145;
        break;
    default:
        off = 140;
        break;
    }

    mult = *(s8 *)(obj + off);
    dmg = (s16)((s32)mult * (s32)atk);
    if (dmg > 0) {
        if (dmg_prev == 0) {
            *(s8 *)(obj + 16) = 1;
            *(s8 *)(obj + 17) = 1;
        }
        *(s8 *)(obj + 146) = (s8)dmg;
        *(s8 *)(obj + 137) = (s8)(*(s8 *)(obj + 137) - (s8)dmg);
        (*(s16 *)0x060908F8)++;
        se = FUN_060098c4(other);
        FUN_0602c84c(3, se + 7, 0);
        *(u32 *)(obj + 100) = 0;
    }

    return (s32)dmg;
}
