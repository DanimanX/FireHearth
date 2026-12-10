/* Translation unit tu_0601605c (0x0601605C..0x0601626C, 528 bytes)
 *
 * Character/action trigger helpers: one-shot latch handler, hold-counter
 * entity spawner, and input/state bitflag updater.
 *
 * Note: all 3 functions call external routines, so verify_func.py reports
 * PARTIAL/CLOSE rather than MATCHING due to unrelocated external call slots.
 */
#include "sh2.h"

#define G_0609AB00 (*(u8 *)0x0609AB00)
#define G_0609AB02 (*(u8 *)0x0609AB02)
#define G_0609AB06 (*(s8 *)0x0609AB06)
#define G_0609AB0E (*(s16 *)0x0609AB0E)
#define G_0609AB2C (*(u32 *)0x0609AB2C)
#define G_060A4816 (*(u16 *)0x060A4816)
#define G_060A4818 (*(u16 *)0x060A4818)
#define G_060A4856 (*(s8 *)0x060A4856)
#define G_060A48C0 (*(s8 *)0x060A48C0)
#define G_060A4928 (*(u32 *)0x060A4928)
#define G_060BFBBC (*(u16 *)0x060BFBBC)
#define G_060BFBC0 (*(u16 *)0x060BFBC0)
#define G_060BFBCC (*(s16 *)0x060BFBCC)
#define G_060BFC5E (*(s8 *)0x060BFC5E)

extern void FUN_06016678(void);
extern s16 FUN_06027f50(s16 arg0);
extern u32 FUN_060091a2(s32 id);
extern u32 FUN_06007ccc(u32 fn, s32 arg1);
extern void FUN_06008edc(u32 ent, s32 a, s32 b);
extern void FUN_06009108(u32 ent, u32 res);
extern void FUN_060092ae(u32 res);
extern void FUN_0600b07c(u32 ptr, s32 a, s32 b, s32 c, s32 d);
extern s32 FUN_060416be(void);

/* ROM 0x0601605C */
// @func 0x0601605C DECOMPILED
s32 FUN_0601605c(u8 *obj)
{
    s8 c;

    if (G_0609AB00 == 0) {
        return 0;
    }
    c = (s8)obj[0xFB];
    if (c == 2) {
        if (G_060A48C0 <= G_060BFC5E) {
            FUN_06016678();
        }
    } else {
        FUN_06016678();
    }
    G_0609AB00 = 0;
    return 1;
}

/* ROM 0x0601609A */
// @func 0x0601609A DECOMPILED
s32 FUN_0601609a(u8 *obj)
{
    s8 id;
    s8 idx;
    s16 cnt;
    u32 res;
    u32 ent;
    s8 val;

    id = (s8)obj[251];
    idx = (s8)((id * 5) * 2);
    if (*(s8 *)(0x060BFC4A + (s32)idx) == 0) {
        return 0;
    }
    if (G_060A4856 != 0) {
        return 0;
    }
    if (FUN_06027f50(G_060BFBCC) == 0) {
        return 0;
    }

    if (G_0609AB06 != 0 || (G_060A4816 & G_060BFBBC) == 0) {
        G_0609AB0E = 0;
        return 0;
    }

    cnt = (s16)(G_0609AB0E + 1);
    G_0609AB0E = cnt;
    if (cnt < 10) {
        return 0;
    }

    id = (s8)obj[251];
    res = FUN_060091a2((s32)id * 10 + 203);
    ent = FUN_06007ccc(0x06018656, 0);
    FUN_06008edc(ent, 0, 0);
    FUN_06009108(ent, res);

    val = *(s8 *)(res + 16);
    *(s8 *)(ent + 135) = val;
    *(s8 *)(ent + 134) = val;
    *(u32 *)(ent + 192) = res;
    FUN_060092ae(res);

    *(s8 *)(ent + 96) = (s8)obj[96];
    FUN_0600b07c(ent + 20, 2, 0, 0, 0);
    *(u32 *)(ent + 200) = 0x0600AE74;
    *(u32 *)(ent + 196) = 0x0600B440;
    G_0609AB06 = 1;
    return 1;
}

/* ROM 0x060161A4 */
// @func 0x060161A4 DECOMPILED
void FUN_060161a4(u8 *obj)
{
    s8 code;
    u8 bit;

    code = (s8)obj[12];
    bit = 0;

    if (G_060A4928 != 0 ||
        FUN_060416be() != 0 ||
        code == 10 || code == 11 || code == 12 ||
        code == 14 || code == 16 || code == 17 ||
        G_0609AB00 != 0) {
        bit = 0;
    } else if ((G_060A4818 & G_060BFBC0) == 0) {
        if ((G_0609AB2C & 0x2000) != 0x2000) {
            bit = 1;
        }
    }
    G_0609AB02 |= bit;
}
