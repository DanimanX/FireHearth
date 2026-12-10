/* ROM 0x0601609A */
// @func 0x0601609A DECOMPILED
#include "sh2.h"

extern s16 FUN_06027f50(s16 arg0);
extern u32 FUN_060091a2(s32 id);
extern u32 FUN_06007ccc(u32 fn, s32 arg1);
extern void FUN_06008edc(u32 ent, s32 a, s32 b);
extern void FUN_06009108(u32 ent, u32 res);
extern void FUN_060092ae(u32 res);
extern void FUN_0600b07c(u32 ptr, s32 a, s32 b, s32 c, s32 d);

/* Checks global flags and input hold counter (*(s16 *)0x0609AB0E >= 10);
 * when ready, spawns and initializes an entity via FUN_060091a2 /
 * FUN_06007ccc / FUN_06008edc / FUN_06009108 / FUN_060092ae / FUN_0600b07c,
 * sets *(s8 *)0x0609AB06 = 1, and returns 1 (otherwise 0). */
s32 FUN_0601609a(u32 obj)
{
    s8 id;
    s8 idx;
    s16 cnt;
    u32 res;
    u32 ent;
    s8 val;

    id = *(s8 *)(obj + 251);
    idx = (s8)((id * 5) * 2);
    if (*(s8 *)(0x060BFC4A + (s32)idx) == 0) {
        return 0;
    }
    if (*(s8 *)0x060A4856 != 0) {
        return 0;
    }
    if (FUN_06027f50(*(s16 *)0x060BFBCC) == 0) {
        return 0;
    }

    if (*(s8 *)0x0609AB06 != 0 ||
        ((*(u16 *)0x060A4816) & (*(u16 *)0x060BFBBC)) == 0) {
        *(s16 *)0x0609AB0E = 0;
        return 0;
    }

    cnt = (s16)(*(s16 *)0x0609AB0E + 1);
    *(s16 *)0x0609AB0E = cnt;
    if (cnt < 10) {
        return 0;
    }

    id = *(s8 *)(obj + 251);
    res = FUN_060091a2((s32)id * 10 + 203);
    ent = FUN_06007ccc(0x06018656, 0);
    FUN_06008edc(ent, 0, 0);
    FUN_06009108(ent, res);

    val = *(s8 *)(res + 16);
    *(s8 *)(ent + 135) = val;
    *(s8 *)(ent + 134) = val;
    *(u32 *)(ent + 192) = res;
    FUN_060092ae(res);

    *(s8 *)(ent + 96) = *(s8 *)(obj + 96);
    FUN_0600b07c(ent + 20, 2, 0, 0, 0);
    *(u32 *)(ent + 200) = 0x0600AE74;
    *(u32 *)(ent + 196) = 0x0600B440;
    *(s8 *)0x0609AB06 = 1;
    return 1;
}
