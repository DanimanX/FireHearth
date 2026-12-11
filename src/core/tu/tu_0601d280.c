/* Translation unit tu_0601d280 (0x0601D280..0x0601D770) */
#include "sh2.h"

extern s32 FUN_0603f76e(void);
extern s32 FUN_0601d930(u8 *item);
extern s32 FUN_0601d9e4(u8 *item);
extern s32 FUN_0601da8e(u8 *item);
extern void FUN_0604162a(s32 id);
extern s32 FUN_0600613c(void);
extern void FUN_0600603e(void);
extern void FUN_06030e88(void);

extern void FUN_06005b24(void);
extern void FUN_06030e6e(void);
extern s32 FUN_06030e7e(void);
extern void FUN_0601d896(s16 a);
extern void FUN_060165fe(u8 *ent);
extern void FUN_0601661a(u8 *ent);
extern void FUN_06018f3a(void);
extern void FUN_06018ff0(void);
extern s16 FUN_0600ca10(u8 *ent, s32 a, s32 b, s16 w, s16 h);
extern void FUN_0600b424(void *dst, void *src);
extern void FUN_060164e8(u8 *ent);
extern void FUN_0601959e(s32 idx);
extern void FUN_06019624(s32 idx);
extern void FUN_0602c920(void);
extern void FUN_06016028(u8 *ent);
extern void FUN_06016382(u8 *ent);
extern void FUN_0601626c(u8 *ent);
extern void FUN_0601e034(void);
extern void FUN_06041538(void);
extern void FUN_06016854(u8 *ent);

#define G_0609AB12 (*(volatile u8 *)0x0609AB12)
#define G_0609AB98 (*(volatile u8 *)0x0609AB98)
#define G_0609AC3A (*(volatile s8 *)0x0609AC3A)
#define G_0609AC3B (*(volatile u8 *)0x0609AC3B)
#define G_0609AC3C (*(volatile u8 *)0x0609AC3C)
#define G_0609AD69 (*(volatile u8 *)0x0609AD69)
#define G_060A141C (*(volatile u32 *)0x060A141C)
#define G_060A1455 (*(volatile u8 *)0x060A1455)
#define G_060A481C ((u8 **)0x060A481C)
#define G_060A4828 ((u8 **)0x060A4828)
#define G_060A4859 (*(volatile u8 *)0x060A4859)
#define G_060A4868 (*(volatile u32 *)0x060A4868)
#define G_060A4928 (*(volatile u32 *)0x060A4928)
#define G_060BFBCC (*(volatile u16 *)0x060BFBCC)
#define G_060BFBCE (*(volatile u16 *)0x060BFBCE)
#define G_060BFC4A ((u8 *)0x060BFC4A)

/* @func 0x0601D280 DECOMPILED */
void FUN_0601d280(void)
{
    u8 **active_ptr;
    s16 count;
    u8 *player;
    s8 pstate;
    u8 area;
    u8 **list;
    u8 *item;
    s32 a;
    s32 b;
    s32 c;

    if (*(s16 *)0x0607AF5E == -1) {
        return;
    }

    active_ptr = (u8 **)0x060A4928;
    count = *(s16 *)0x0609AD60;
    if (count != 0) {
        if (FUN_0603f76e() != 0) {
            return;
        }
        if (*(s16 *)0x060A48F0 != 0) {
            return;
        }

        player = *(u8 **)0x060A481C;
        pstate = *(s8 *)(player + 12);
        if (pstate == 8 || pstate == 10 || pstate == 14 || pstate == 11 || pstate == 12) {
            return;
        }

        if (*(s8 *)0x0609AB09 != 0) {
            area = *(u8 *)0x0609AB0A;
            if (area == 201 || area == 202 || area == 211 ||
                area == 212 || area == 220 || area == 221) {
                return;
            }
        }

        if (*active_ptr != 0) {
            return;
        }

        list = (u8 **)0x0609AC60;
        while (count-- != 0) {
            item = *list;
            a = FUN_0601d930(item);
            b = FUN_0601d9e4(item);
            c = FUN_0601da8e(item);

            if (*(s8 *)(item + 18) != -1 && a >= 1 && c == 1) {
                *(s8 *)0x060A4856 = 1;
            }
            if (a == 2) {
                a = 0;
            }

            if ((b * a) * c != 0) {
                if (a == 1) {
                    player = *(u8 **)0x060A481C;
                    FUN_0604162a((s32)*(s16 *)(item + 2) + (s32)*(s8 *)(player + 0xFB));
                    break;
                } else {
                    *active_ptr = item;
                    if (*(s16 *)(item + 2) >= 0) {
                        if (FUN_0600613c() == 0) {
                            FUN_0600603e();
                        }
                        break;
                    }
                }
            }
            list++;
        }
    }

    if (*active_ptr == 0 && *(s8 *)0x0609AD69 != 0) {
        FUN_06030e88();
        *(s8 *)0x0609AD69 = 0;
    }
}

/* @func 0x0601D43A DECOMPILED */
void FUN_0601d43a(void)
{
    u8 **party;
    u8 **chars;
    u8 *slot;
    u8 *evt;
    u16 saved_w0;
    u16 saved_w1;
    u32 saved_l2;
    u16 new_w0;
    u16 new_w1;
    u32 new_l2;
    s32 i;

    if (G_060A4928 == 0) {
        return;
    }

    if (G_0609AD69 == 0) {
        FUN_06030e6e();
        while (FUN_06030e7e() == 0) {
            FUN_06005b24();
        }
        G_0609AD69 = 1;
    }

    party = G_060A481C;
    if (G_0609AC3A > 0) {
        *(u16 *)(party[0] + 0x80) = (u16)(*(u16 *)(party[0] + 0x80) & 0xFFFE);
        G_0609AC3A = 0;
        G_0609AC3B = 0;
        G_0609AC3C = 0;
    }

    evt = (u8 *)G_060A4928;
    FUN_0601d896(*(s16 *)(evt + 2));

    if (G_0609AB98 != 0) {
        chars = G_060A4828;
        slot = G_060BFC4A;
        for (i = 0; i < 3; i++) {
            if (slot[9] == 0) {
                *(s32 *)(chars[i] + 60) = -13107;
                FUN_060165fe(chars[i]);
                FUN_0601661a(chars[i]);
            }
            slot += 10;
        }

        while (*(s32 *)(party[0] + 36) != 0 ||
               *(s32 *)(party[1] + 36) != 0 ||
               *(s32 *)(party[2] + 36) != 0) {
            FUN_06005b24();
        }
    }

    FUN_06018f3a();
    FUN_06018ff0();

    evt = (u8 *)G_060A4928;
    if (*(s16 *)(evt + 2) >= 0) {
        if (FUN_0600ca10(party[1], 0, 0, 0x0140, 0x00E0) == 0) {
            FUN_0600b424(party[1] + 28, party[0] + 28);
            *(s32 *)(party[1] + 36) = 0;
            party[1][96] = party[0][96];
            party[1][162] = party[0][162];
            party[1][163] = party[0][163];
            FUN_060164e8(party[1]);
        }

        if (FUN_0600ca10(party[2], 0, 0, 0x0140, 0x00E0) == 0) {
            FUN_0600b424(party[2] + 28, party[0] + 28);
            *(s32 *)(party[2] + 36) = 0;
            party[2][96] = party[0][96];
            party[2][162] = party[0][162];
            party[2][163] = party[0][163];
            FUN_060164e8(party[2]);
        }

        FUN_0601959e(0);
        if (G_060BFBCC != 1) {
            FUN_0601959e(1);
            FUN_0601959e(2);
        }
    }

    saved_w0 = G_060BFBCC;
    saved_w1 = G_060BFBCE;
    saved_l2 = G_060A141C;

    FUN_0602c920();

    G_060A4868 = 0;
    FUN_06016028(party[0]);
    FUN_06016382(party[0]);
    FUN_0601626c(party[0]);

    G_060A4859 = 1;
    evt = (u8 *)G_060A4928;
    ((void (*)(void))(*(u32 *)(evt + 20)))();
    G_060A4859 = 0;

    FUN_0601e034();

    new_w0 = G_060BFBCC;
    new_w1 = G_060BFBCE;
    new_l2 = G_060A141C;

    G_060BFBCC = saved_w0;
    G_060BFBCE = saved_w1;
    G_060A141C = saved_l2;

    evt = (u8 *)G_060A4928;
    if (*(s16 *)(evt + 2) >= 0) {
        FUN_0601959e((s32)*(s8 *)(party[0] + 0xFB));
        if (G_060BFBCC != 1) {
            FUN_06019624((s32)*(s8 *)(party[1] + 0xFB));
            FUN_06019624((s32)*(s8 *)(party[2] + 0xFB));
        }
    }

    G_060A4928 = 0;
    G_0609AB12 = 1;
    FUN_06005b24();
    FUN_06005b24();
    G_0609AB12 = 0;
    FUN_06041538();

    G_060BFBCC = new_w0;
    G_060BFBCE = new_w1;
    G_060A141C = new_l2;

    chars = G_060A4828;
    slot = G_060BFC4A;
    for (i = 0; i < 3; i++) {
        if (slot[9] != 0) {
            FUN_06016854(chars[i]);
        }
        slot += 10;
    }

    G_060A1455 = 0;
}
