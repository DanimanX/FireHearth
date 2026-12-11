/* Translation unit tu_06041174 (0x06041174..0x06041600, 1164 bytes) */
#include "sh2.h"

#define G_060A13D0 (*(u16 *)0x060A13D0)
#define G_060A6968 ((u8 *)0x060A6968)
#define G_060A6B4A (*(volatile s16 *)0x060A6B4A)
#define G_060A6B4C (*(volatile u32 *)0x060A6B4C)
#define G_060BFBB8 (*(u8 *)0x060BFBB8)

extern void FUN_06005b24(void);
extern u32 FUN_06056308(void);
extern void FUN_060af91c(s32 slot);
extern void FUN_060af756(s32 slot, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern u16 FUN_060afa2c(s32 slot);
extern void FUN_060a99dc(void *dst, u32 src, s32 arg2);
extern void FUN_060b0514(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32 arg5, u32 arg6);

/* @func 0x06041174 DECOMPILED */
void FUN_06041174(void)
{
    u8 *slot0;
    u8 *slot1;
    u8 *slot2;

    slot0 = G_060A6968;
    slot1 = slot0 + 0xA0;
    slot2 = slot0 + 0x140;

    if (G_060BFBB8 == 0) {
        goto check_no_skip;
    loop_no_skip:
        FUN_06005b24();
    check_no_skip:
        if ((*(u32 *)slot0 != 0 && *(s16 *)(slot0 + 14) > 0) ||
            (*(u32 *)slot1 != 0 && *(s16 *)(slot1 + 14) > 0) ||
            (*(u32 *)slot2 != 0 && *(s16 *)(slot2 + 14) > 0)) {
            goto loop_no_skip;
        }
    } else {
        goto check_skip;
    loop_skip:
        FUN_06005b24();
    check_skip:
        if (((*(u32 *)slot0 != 0 && *(s16 *)(slot0 + 14) > 0) ||
             (*(u32 *)slot1 != 0 && *(s16 *)(slot1 + 14) > 0) ||
             (*(u32 *)slot2 != 0 && *(s16 *)(slot2 + 14) > 0)) &&
            ((~G_060A13D0) & 0x70) != 0) {
            goto loop_skip;
        }
    }
}

/* @func 0x06041204 DECOMPILED */
void FUN_06041204(void)
{
    u16 slot_idx;
    s16 base_x;
    volatile u8 *slot;
    u8 *base;
    u8 *hdr;
    u8 *anim_tbl;
    u8 *frame_tbl;
    u8 *cell_tbl;
    u8 *script;
    u8 cmd;
    u8 val;
    s16 t;
    s16 anim_id;
    s16 frame_id;
    u16 *anim_entry;
    u16 *fp;
    u16 *cp;
    s32 rem;
    volatile u8 *out_part;
    s16 px;
    s16 py;
    s16 cell_id;
    s16 flip;
    s16 w;
    s16 h;
    u16 off;

    if (G_060A6B4C == 0) {
        return;
    }

    slot = G_060A6968;
    slot_idx = 0;
    base_x = 76;

    while (slot_idx < 3) {
        base = *(u8 * volatile *)slot;
        if (base != 0) {
            hdr = base + (s32)(*(volatile s16 *)(slot + 6)) * 76;
            anim_tbl = base + *(u32 *)(hdr + 0);
            frame_tbl = base + *(u32 *)(hdr + 4);
            cell_tbl = base + *(u32 *)(hdr + 8);

            if (*(volatile s16 *)(slot + 14) < 0) {
                t = (s16)(*(volatile s16 *)(slot + 14) + 1);
                *(volatile s16 *)(slot + 14) = t;
                if (t == 0) {
                    *(volatile s16 *)(slot + 14) = 1;
                    *(volatile s16 *)(slot + 16) = 1;
                    *(u8 * volatile *)(slot + 0x98) = (u8 *)0x0607A880;
                }
            }

            if (*(volatile s16 *)(slot + 14) > 0) {
                t = (s16)(*(volatile s16 *)(slot + 14) - 1);
                *(volatile s16 *)(slot + 14) = t;
                if (t == 0) {
                    t = (s16)(*(volatile s16 *)(slot + 16) - 1);
                    *(volatile s16 *)(slot + 16) = t;
                    if (t == 0) {
                        script = *(u8 * volatile *)(slot + 0x98);
                        cmd = *script++;
                        *(u8 * volatile *)(slot + 0x98) = script;

                        if (cmd == 0) {
                            *(volatile s16 *)(slot + 12) =
                                (s16)(-(s32)(FUN_06056308() & 0xFF) - 128);
                            *(volatile s16 *)(slot + 16) =
                                (s16)(*(volatile s16 *)(slot + 16) + 1);
                            *(volatile s16 *)(slot + 14) = *(volatile s16 *)(slot + 12);
                        } else if (cmd == 1) {
                            *(volatile s16 *)(slot + 22) = 0;
                            *(volatile s16 *)(slot + 8) = -1;
                            slot_idx++;
                            base_x = (s16)(base_x + 84);
                            continue;
                        } else {
                            val = (u8)(cmd - 2);
                            if (val >= 10) {
                                if (val >= 16) {
                                    val = (u8)(val - 14);
                                    *(volatile s16 *)(slot + 12) = 8;
                                } else {
                                    val = (u8)(val - 8);
                                    *(volatile s16 *)(slot + 12) = 6;
                                }
                            } else {
                                off = ((u16 *)anim_tbl)[val];
                                *(volatile s16 *)(slot + 12) =
                                    *(s16 *)(anim_tbl + (s32)(s16)off * 2 + 2);
                            }
                            *(volatile s16 *)(slot + 8) = (s16)val;
                            off = ((u16 *)anim_tbl)[val];
                            *(volatile s16 *)(slot + 16) =
                                *(s16 *)(anim_tbl + (s32)(s16)off * 2);
                            *(volatile s16 *)(slot + 14) = *(volatile s16 *)(slot + 12);
                        }
                    } else {
                        *(volatile s16 *)(slot + 14) = *(volatile s16 *)(slot + 12);
                    }
                }
            }

            anim_id = *(volatile s16 *)(slot + 8);
            if (anim_id >= 0) {
                off = ((u16 *)anim_tbl)[anim_id];
                anim_entry = (u16 *)(anim_tbl + (s32)(s16)off * 2);
                frame_id = (s16)anim_entry[
                    (s16)(anim_entry[0] - *(volatile s16 *)(slot + 16)) + 2];
                if (frame_id != *(volatile s16 *)(slot + 10)) {
                    *(volatile s16 *)(slot + 10) = frame_id;
                    slot[0x9C] = 1;
                }

                off = ((u16 *)frame_tbl)[frame_id];
                fp = (u16 *)(frame_tbl + (s32)(s16)off * 2);
                *(volatile s16 *)(slot + 22) = (s16)*fp++;
                rem = (s32)(*(volatile s16 *)(slot + 22));
                out_part = slot + 24;

                while (rem != 0) {
                    px = (s16)*fp++;
                    py = (s16)*fp++;
                    cell_id = (s16)*fp++;
                    flip = (s16)(*fp++ ^ *(volatile s16 *)(slot + 18));

                    off = ((u16 *)cell_tbl)[cell_id];
                    cp = (u16 *)(cell_tbl + (s32)(s16)off * 2);
                    w = (s16)*cp++;
                    h = (s16)*cp++;

                    if ((flip & 1) != 0) {
                        px = (s16)(-px - w);
                    }
                    if ((flip & 2) != 0) {
                        py = (s16)(-py - h);
                    }

                    *(volatile s16 *)(out_part + 0) = (s16)(px + base_x);
                    *(volatile s16 *)(out_part + 2) = (s16)(py + 145);
                    *(volatile s16 *)(out_part + 4) = w;
                    *(volatile s16 *)(out_part + 6) = h;
                    *(volatile s16 *)(out_part + 8) = flip;
                    *(volatile u32 *)(out_part + 12) = (u32)cp;

                    out_part += 16;
                    rem--;
                }
            }
        }

        slot += 0xA0;
        slot_idx++;
        base_x = (s16)(base_x + 84);
    }
}

/* @func 0x06041408 DECOMPILED */
void FUN_06041408(void)
{
    u32 group;
    u32 item;
    s32 slot;
    s32 count;
    s32 rem;
    s32 param_step;
    u16 group_idx;
    s16 slot_off;
    u16 vram_off;

    if (G_060A6B4C == 0UL) {
        return;
    }

    group = 0x060A6968UL;
    param_step = 0;
    slot_off = 0;

    for (group_idx = 0; group_idx < 3U; group_idx++) {
        slot = (s32)G_060A6B4A + (s32)slot_off;
        item = group + 24UL;
        count = (s32)(*(volatile s16 *)(group + 22));

        while (count != 0) {
            if (*(volatile s8 *)(group + 0x9C) != 0) {
                FUN_060af91c(slot);
                FUN_060af756(
                    slot,
                    32,
                    0x5300,
                    (s32)(*(volatile s16 *)(item + 4)),
                    (s32)(*(volatile s16 *)(item + 6)),
                    0
                );
                vram_off = FUN_060afa2c(slot);
                FUN_060a99dc(
                    (void *)(0x05C00000UL + ((u32)vram_off << 3)),
                    *(volatile u32 *)(item + 12),
                    param_step
                );
            }
            FUN_060b0514(
                0x03BF,
                ((s32)(*(volatile s16 *)(item + 8))) << 4,
                0x08A0,
                0x5300,
                slot,
                item,
                0x0000FFFFUL
            );
            slot++;
            item += 16UL;
            count--;
        }

        if (*(volatile s8 *)(group + 0x9C) != 0) {
            *(volatile u8 *)(group + 0x9C) = 0;
            rem = 8 - (s32)(*(volatile s16 *)(group + 22));
            while (rem != 0) {
                FUN_060af91c(slot);
                slot++;
                rem--;
            }
        }

        group += 0x00A0UL;
        slot_off = (s16)(slot_off + 8);
        param_step += 32;
    }
}
