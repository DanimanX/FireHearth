/* Translation unit tu_060190e0 (0x060190E0..0x0601948C, 940 bytes) */
#include "sh2.h"

extern void FUN_0600b006(u8 *, u32);
extern void FUN_0600b07c(u8 *, s32, s32, s32, u32);
extern void FUN_0601959e(s32);
extern void FUN_06019624(s32);
extern void FUN_06018ff0(void);
extern void FUN_06018f3a(void);
extern void FUN_0600e6c0(void);
extern void FUN_0600e698(void);
extern void FUN_0601d198(s32);

extern s32 FUN_0601d252(void);
extern void FUN_0601cf08(void);
extern void FUN_0601d1c6(s32 idx);
extern s16 FUN_06027d86(s16 arg0, s32 arg1);

#define G_0609AB00 (*(volatile u8 *)0x0609AB00)
#define G_0609AB01 (*(volatile u8 *)0x0609AB01)
#define G_0609AB02 (*(volatile u8 *)0x0609AB02)
#define G_060A141C (*(volatile u32 *)0x060A141C)
#define G_060A1455 (*(volatile u8 *)0x060A1455)
#define G_060A481C ((volatile u32 *)0x060A481C)
#define G_060A4834 (*(volatile s8 *)0x060A4834)
#define G_060A48C4 (*(volatile s16 *)0x060A48C4)
#define G_060BFBCC (*(volatile s16 *)0x060BFBCC)
#define G_060BFC30 (*(volatile s8 *)0x060BFC30)
#define G_060BFC4A ((volatile u8 *)0x060BFC4A)

/* @func 0x060190E0 DECOMPILED */
void FUN_060190e0(void)
{
    u8 backup[3][288];
    u8 **party_by_id;
    u8 **party_by_slot;
    s32 slot;
    s32 i;
    s32 j;
    u8 *src;
    u8 *obj;
    u8 *pobj;
    u8 *info;
    u8 *stat;
    s8 cur_party;
    u8 char_id;
    u32 anim;

    if (G_060BFC30 == G_060A4834) {
        return;
    }

    party_by_id = (u8 **)0x060A4828;
    party_by_slot = (u8 **)0x060A481C;

    for (i = 0; i < 3; i++) {
        src = party_by_id[i];
        for (j = 0; j < 288; j++) {
            backup[i][j] = src[j];
        }
    }

    for (slot = 0; slot < 3; slot++) {
        cur_party = G_060BFC30;
        char_id = ((const u8 *)0x0605DBC0)[(s8)(cur_party * 3) + slot];
        obj = party_by_slot[slot];

        *(u32 *)(obj + 64) = ((const u32 *)0x0605A6B8)[char_id];
        info = (u8 *)0x0609AA90 + (s8)(char_id * 36);
        *(u32 *)(obj + 68) = *(u32 *)(info + 8);
        *(u16 *)(obj + 0x84) = *(const u16 *)((const u8 *)0x0605A6E4 + (s8)(char_id * 6));
        *(u32 *)(obj + 0xBC) = *(u32 *)(info + 16);
        *(u8 *)(obj + 0xFA) = (u8)slot;
        *(u8 *)(obj + 0xFB) = char_id;
        *(u16 *)(obj + 20) = (u16)char_id;
        *(u16 *)(obj + 22) = (u16)slot;
        party_by_id[char_id] = obj;

        if (slot == 0) {
            FUN_0600b07c(obj + 20, 1, 0, 0, 0x0605A6F6U);
            FUN_0601959e(char_id);
        } else if (slot == 1 || slot == 2) {
            FUN_0600b07c(obj + 20, 0x0100, 0, 0, 0U);
            FUN_06019624(char_id);
        }

        pobj = party_by_id[char_id];
        stat = (u8 *)0x060BFC4A + (s8)(char_id * 10);
        *(u8 *)(pobj + 0x89) = *(u8 *)(stat + 2);

        if (*(s8 *)(stat + 9) != 0) {
            FUN_0600b006(pobj + 20, 0x0605A584U);
        } else {
            switch (*(s8 *)(pobj + 12)) {
            case 1:
                anim = 0x0605A474U;
                break;
            case 2:
                anim = 0x0605A484U;
                break;
            case 3:
            case 15:
                anim = 0x0605A494U;
                break;
            case 4:
                anim = 0x0605A4A4U;
                break;
            case 5:
                anim = 0x0605A4B4U;
                break;
            case 6:
                anim = 0x0605A4C4U;
                break;
            case 16:
                anim = 0x0605A554U;
                break;
            default:
                if (*(u32 *)(pobj + 72) != 0U) {
                    anim = *(u32 *)(pobj + 72);
                } else {
                    anim = 0x0605A474U;
                }
                break;
            }
            FUN_0600b006(pobj + 20, anim);
        }
    }

    if (*(s8 *)(party_by_slot[0] + 12) == 13) {
        FUN_0600b006(party_by_slot[0] + 20, 0x0605A474U);
        *(s8 *)(party_by_slot[0] + 12) = 1;
    }

    FUN_06018ff0();
    FUN_06018f3a();
    FUN_0600e6c0();
    FUN_0600e698();

    cur_party = G_060BFC30;
    G_060A4834 = cur_party;
    G_060A48C4 = cur_party;
    FUN_0601d198(cur_party);

    G_0609AB00 = 0;
    G_0609AB01 = 0;
    G_0609AB02 = 0;
    (void)backup;
}

/* @func 0x060193A2 DECOMPILED */
void FUN_060193a2(void)
{
    u32 obj0;
    u32 obj1;
    u32 obj2;

    if (FUN_0601d252() == 0) {
        return;
    }

    FUN_0601cf08();
    FUN_0601d1c6(0);
    FUN_0601d1c6(1);
    FUN_0601d1c6(2);

    obj0 = G_060A481C[0];
    *(volatile u8 *)(obj0 + 12) = 0;
    obj1 = G_060A481C[1];
    *(volatile u8 *)(obj1 + 12) = 0;
    obj2 = G_060A481C[2];
    *(volatile u8 *)(obj2 + 12) = 0;

    G_060BFC4A[9] = 0;
    G_060BFC4A[8] = 0;
    G_060BFC4A[19] = 0;
    G_060BFC4A[18] = 0;
    G_060BFC4A[29] = 0;
    G_060BFC4A[28] = 0;

    obj0 = G_060A481C[0];
    *(volatile u16 *)(obj0 + 0x80) = (u16)(*(volatile u16 *)(obj0 + 0x80) & 0xFFFEU);
    obj1 = G_060A481C[1];
    *(volatile u16 *)(obj1 + 0x80) = (u16)(*(volatile u16 *)(obj1 + 0x80) & 0xFFFEU);
    obj2 = G_060A481C[2];
    *(volatile u16 *)(obj2 + 0x80) = (u16)(*(volatile u16 *)(obj2 + 0x80) & 0xFFFEU);

    obj0 = G_060A481C[0];
    *(volatile u32 *)(obj0 + 36) = 0;
    obj1 = G_060A481C[1];
    *(volatile u32 *)(obj1 + 36) = 0;
    obj2 = G_060A481C[2];
    *(volatile u32 *)(obj2 + 36) = 0;

    G_060A1455 = 0;
    G_060BFBCC = FUN_06027d86(G_060BFBCC, 0);
    G_060A141C = 4UL;
}
