/* ROM 0x06041204 */
// @func 0x06041204 DECOMPILED
#include "sh2.h"

/* Updates up to three 0xA0-byte sprite animation slots starting at 0x060A6968
 * when *(u32 *)0x060A6B4C is non-zero. Advances each slot's countdown timers
 * and script pointer (+0x98), resolves the current animation frame and part
 * list, applies horizontal/vertical flip adjustments, and writes 16-byte part
 * descriptors starting at +0x18. */
extern u32 FUN_06056308(void);

#define G_ANIM_ENABLE (*(volatile u32 *)0x060A6B4C)
#define G_ANIM_SLOTS  ((volatile u8  *)0x060A6968)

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

    if (G_ANIM_ENABLE == 0) {
        return;
    }

    slot = G_ANIM_SLOTS;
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
                            *(volatile s16 *)(slot + 12) = (s16)(-(s32)(FUN_06056308() & 0xFF) - 128);
                            *(volatile s16 *)(slot + 16) = (s16)(*(volatile s16 *)(slot + 16) + 1);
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
                                *(volatile s16 *)(slot + 12) = *(s16 *)(anim_tbl + (s32)(s16)off * 2 + 2);
                            }
                            *(volatile s16 *)(slot + 8) = (s16)val;
                            off = ((u16 *)anim_tbl)[val];
                            *(volatile s16 *)(slot + 16) = *(s16 *)(anim_tbl + (s32)(s16)off * 2);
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
                frame_id = (s16)anim_entry[(s16)(anim_entry[0] - *(volatile s16 *)(slot + 16)) + 2];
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
