/* ROM 0x0600BA06 */
// @func 0x0600BA06 DECOMPILED
#include "sh2.h"

extern void FUN_0600bf1c(u32 *out0, u32 *out1, u8 *sub);
extern void FUN_0600bf82(u32 *out0, u32 *out1, u8 *sub);
extern u32  FUN_0600bacc(u8 *obj, u8 *entry, u32 a0, u32 a1, s32 a2);

/* Evaluates an object's 8-byte-entry list at obj+0x44 against flag bits in
 * obj+0x6C, accumulating FUN_0600bacc results until an entry has a negative
 * halfword at +4, then sets or clears bit 1 of the status word at obj+0x6E. */
void FUN_0600ba06(u8 *obj)
{
    u8 *entry;
    u16 flags;
    u16 do_a;
    u16 do_b;
    u32 a0;
    u32 a1;
    u32 b0;
    u32 b1;
    u32 acc;

    entry = *(u8 **)(obj + 68);
    flags = *(u16 *)(obj + 108);
    do_a = (u16)(((flags & 1u) == 0) ? 1 : 0);
    do_b = (u16)(((flags & 4u) == 0) ? 1 : 0);

    if (do_a != 0) {
        FUN_0600bf1c(&a0, &a1, obj + 8);
    }
    if (do_b != 0) {
        FUN_0600bf82(&b0, &b1, obj + 8);
    }

    acc = 0;
    for (;;) {
        if (do_a != 0) {
            acc |= FUN_0600bacc(obj, entry, a0, a1, -1);
        }
        if (*(s16 *)(entry + 4) < 0) {
            break;
        }
        entry += 8;
    }

    if (acc != 0) {
        *(u16 *)(obj + 110) |= 2u;
    } else {
        *(u16 *)(obj + 110) &= (u16)0xFFFDu;
    }
}
