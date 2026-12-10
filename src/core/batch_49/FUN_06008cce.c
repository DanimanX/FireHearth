/* ROM 0x06008CCE */
// @func 0x06008CCE DECOMPILED
#include "sh2.h"

extern void  FUN_0600801a(void);
extern s8    FUN_06027dd8(void);
extern s8    FUN_06009412(s16 x, s16 y);
extern u8   *FUN_06008632(u8 *entry);
extern u8   *FUN_060088c4(s16 id);
extern u8   *FUN_06007ccc(u32 arg0, s8 arg1);
extern void  FUN_06008edc(u8 *actor, u8 *entry, u8 *obj);
extern u8   *FUN_060091a2(s16 id);
extern void  FUN_06009108(u8 *actor, u8 *res);
extern void  FUN_06007ae8(s32 dst_off, s32 count, const void *src);
extern void  FUN_06042e00(void *msg);
extern void  FUN_06042e04(void);

void FUN_06008cce(void)
{
    u8 *entry;
    s8 cur_zone;
    s8 cur_state;
    s8 zone;
    u8 type;
    u8 *existing;
    u8 *actor;
    u8 *obj;
    u8 *res;
    u8 *player;
    s32 bit_flag;
    s16 pal_idx;
    s16 pal_start;
    s32 i;
    u8 *pal_ent;
    u8 pal_val;

    FUN_0600801a();

    entry = *(u8 **)(0x06057B60 + ((s32)*(s16 *)0x060BFBCC << 2));
    if (entry == (u8 *)0) {
        return;
    }

    cur_zone = *(s8 *)0x060A1479;
    cur_state = FUN_06027dd8();

    while (*(s16 *)entry >= 0) {
        zone = FUN_06009412(*(s16 *)(entry + 2), *(s16 *)(entry + 4));
        type = (u8)((*(u8 *)(entry + 6)) >> 6);

        if (type == 2) {
            entry += 12;
            continue;
        }
        if (type == 3 && cur_state != *(s8 *)(entry + 9)) {
            entry += 12;
            continue;
        }

        if (type == 1) {
            if (*(s8 *)0x060A1430 != 0) {
                player = *(u8 **)0x060A481C;
                bit_flag = ((*(u8 *)(entry + 6) & 0x20U) != 0) ? 1 : 0;
                if (bit_flag != (s32)*(s8 *)(player + 96)) {
                    entry += 12;
                    continue;
                }
            }
            existing = FUN_06008632(entry);
        } else {
            existing = (u8 *)0;
        }

        if ((s32)zone != (s32)cur_zone && existing == (u8 *)0) {
            entry += 12;
            continue;
        }

        if (*(s8 *)0x060A1430 != 0) {
            player = *(u8 **)0x060A481C;
            bit_flag = ((*(u8 *)(entry + 6) & 0x20U) != 0) ? 1 : 0;
            if (bit_flag != (s32)*(s8 *)(player + 96)) {
                entry += 12;
                continue;
            }
        }

        if (existing == (u8 *)0) {
            obj = FUN_060088c4(*(s16 *)entry);
            actor = FUN_06007ccc(*(u32 *)(obj + 4), *(s8 *)(obj + 20));
            FUN_06008edc(actor, entry, obj);
        } else {
            actor = existing;
        }

        res = FUN_060091a2(*(s16 *)entry);
        if (res == (u8 *)0) {
            entry += 12;
            continue;
        }

        if (existing == (u8 *)0) {
            FUN_06009108(actor, res);
        }

        if (*(s8 *)(res + 19) == 2) {
            pal_idx = (s16)(*(s16 *)0x060A142E - (s32)*(s8 *)(res + 17) + 1);
            pal_start = pal_idx;
            for (i = 0; i < (s32)*(s8 *)(res + 17); i++) {
                pal_ent = (u8 *)(*(u32 *)(res + 20) + (u32)(i << 3));
                FUN_06007ae8((s32)(u16)pal_idx << 4,
                             (s32)*(s16 *)(pal_ent + 2),
                             *(const void **)(pal_ent + 4));
                *(u16 *)pal_ent = (u16)pal_idx;
                pal_idx++;
            }
            *(s16 *)0x060A142E = (s16)(pal_start - 1);
            if (*(s16 *)0x060A142E < 32) {
                FUN_06042e00((void *)0x060A75F8);
                FUN_06042e04();
            }
            *(u8 *)(actor + 135) = (u8)pal_start;
            *(u8 *)(actor + 134) = (u8)pal_start;
        } else {
            pal_val = *(u8 *)(res + 16);
            *(u8 *)(actor + 135) = pal_val;
            *(u8 *)(actor + 134) = pal_val;
        }

        *(u32 *)(actor + 192) = (u32)res;
        entry += 12;
    }
}
