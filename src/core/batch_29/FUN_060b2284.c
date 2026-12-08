/* ROM 0x060B2284 */
// @func 0x060B2284 DECOMPILED
#include "sh2.h"

/* Reads a packed 8-byte record out of the 0x72 ('r') block at sp+20 into the
 * three caller pointers.
 *
 * Evidence:
 *   Frame layout: sp+0 = arg1, sp+4 = arg3, sp+8 = arg2 (`mov.l r4,@r15`,
 *   `mov.l r6,@(4,r15)`, `mov.l r5,@(8,r15)`).
 *   pool 0x060B232C = 0x060B7A48 -> FUN_060b7a48(sp+20): r4 = r15 with
 *   `add #20,r4` in the jsr delay slot.  The byte 114 ('r') is then stored at
 *   sp+20 (`mov #114,r3` / `mov.b r3,@r2`).
 *   pool 0x060B2330 = 0x060B7A5A -> FUN_060b7a5a(0, sp+20, sp+12): r4 = 0 in
 *   the jsr delay slot, r5 = sp+20 and r6 = sp+12.  Its r0 result is returned
 *   through r4 in the rts delay slot.
 *   The three outputs, all read from the 8-byte block at sp+12:
 *     `mov.w @(2,r3)` -> *arg2 (zero-extended halfword at sp+14),
 *     `mov.b @(4,r2)` -> *arg3 (zero-extended byte at sp+16),
 *     `mov.l @(4,r2)` -> *arg1, then masked with the pool longword
 *     0x060B2334 = 0x00FFFFFF. */
extern void FUN_060b7a48(u8 *p);
extern u32 FUN_060b7a5a(u32 a, u8 *b, u8 *c);

u32 FUN_060b2284(u32 *out1, u32 *out2, u32 *out3)
{
    u8 frame[28];
    u8 *rec = frame + 12;
    u32 ret;

    *(u32 *)frame = (u32)out1;
    *(u32 *)(frame + 4) = (u32)out3;
    *(u32 *)(frame + 8) = (u32)out2;

    FUN_060b7a48(frame + 20);
    *(u8 *)(frame + 20) = 114;

    ret = FUN_060b7a5a(0, frame + 20, rec);

    *out2 = *(u16 *)(rec + 2);
    *out3 = (u32)*(u8 *)(rec + 4);
    *out1 = *(u32 *)(rec + 4) & 0x00FFFFFFu;

    return ret;
}
