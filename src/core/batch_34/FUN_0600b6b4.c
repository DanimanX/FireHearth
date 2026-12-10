/* ROM 0x0600B6B4 */
// @func 0x0600B6B4 DECOMPILED
#include "sh2.h"

/* Evaluates collision/bounds records in the 8-byte-stride list at *(u8 **)(ent+68).
 * Depending on flags at ent+108 (bits 0 and 2), computes query bounds via
 * FUN_0600bf50 and FUN_0600bfa2, tests each record via FUN_0600b7c0 and
 * FUN_0600b8a6 until a record has a negative s16 at offset +4, and updates
 * bit 1 of *(u16 *)(ent+110) with the combined result. */
extern void FUN_0600bf50(s16 *out0, s16 *out1, u8 *pos);
extern void FUN_0600bfa2(s16 *out0, s16 *out1, u8 *pos);
extern u32  FUN_0600b7c0(u8 *ent, u8 *item, s16 a0, s16 a1, s32 flag);
extern void FUN_0600b8a6(u8 *ent, u8 *item, s16 b0, s16 b1, s32 flag);

void FUN_0600b6b4(u8 *ent)
{
    u8  *item;
    u16  flags;
    u16  do_a;
    u16  do_b;
    s16  a0;
    s16  a1;
    s16  b0;
    s16  b1;
    u32  hit_mask;

    item = *(u8 **)(ent + 68);
    flags = *(u16 *)(ent + 108);
    do_a = (u16)((flags & 1) == 0);
    do_b = (u16)((flags & 4) == 0);

    if (do_a != 0) {
        FUN_0600bf50(&a0, &a1, ent + 8);
    }
    if (do_b != 0) {
        FUN_0600bfa2(&b0, &b1, ent + 8);
    }

    hit_mask = 0;
    for (;;) {
        if (do_a != 0) {
            hit_mask |= FUN_0600b7c0(ent, item, a0, a1, -1);
        }

        if (do_b != 0
            && ((*(u16 *)(item + 6) & 16) == 0)
            && ((*(u16 *)(ent + 110) & 4) == 0)) {
            FUN_0600b8a6(ent, item, b0, b1, -1);
        }

        if (*(s16 *)(item + 4) < 0) {
            break;
        }
        item += 8;
    }

    if (hit_mask != 0) {
        *(u16 *)(ent + 110) |= 2;
    } else {
        *(u16 *)(ent + 110) &= (u16)0xFFFD;
    }
}
