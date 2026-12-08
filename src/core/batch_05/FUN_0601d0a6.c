/* ROM 0x0601D0A6 */
// @func 0x0601D0A6 DECOMPILED
#include "sh2.h"

/* Table walk through two levels of High Work RAM data:
 *   obj = *(u8 **)(0x060A481C + index * 4);   -- pointer table
 *   byte = obj[251];                          -- 0xFB, a per-object index
 * and then a forward call to FUN_0601d0b8(value, byte), which returns the
 * clamped value in r0 - so this routine returns it too (the listing ends in
 * an unconditional `bra` to the callee with no code after it).  The dead spill
 * of the incoming r5 to the frame is a codegen artifact.
 * work/decomp/0601d0b8_FUN_0601d0b8.c shows the callee indexing a 10-byte
 * record table with the byte we hand it. */
extern int FUN_0601d0b8(u32 value, s32 index);

#define G_060A481C 0x060A481Cu

int FUN_0601d0a6(u32 value, s32 index)
{
    u8 *obj = *(u8 **)(G_060A481C + index * 4);

    return FUN_0601d0b8(value, (s32)obj[251]);
}
