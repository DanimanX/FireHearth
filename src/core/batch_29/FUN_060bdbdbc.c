/* ROM 0x060BDBBC */
// @func 0x060BDBBC DECOMPILED
#include "sh2.h"

/* Same shape as FUN_060b2284, but for the 0x50 ('P') block and with three
 * scalar outputs instead of a packed word.
 *
 * Evidence:
 *   Frame layout: sp+0 = arg2 (`mov.l r5,@r15`), sp+4 = arg1
 *   (`mov.l r4,@(4,r15)`), sp+8 = arg3 (`mov.l r6,@(8,r15)`).
 *   pool 0x060BDC60 = 0x060B7A48 -> FUN_060b7a48(sp+20) (r4 = r15 with
 *   `add #20,r4` in the jsr delay slot), then the byte 80 (0x50) is written
 *   at sp+20 (`mov #80,r3` / `mov.b r3,@r2`).
 *   pool 0x060BDC64 = 0x060B7A5A -> FUN_060b7a5a(0, sp+20, sp+12) (r4 = 0 in
 *   the jsr delay slot, r5 = sp+20, r6 = sp+12); its r0 is returned through
 *   the `mov r4,r0` in the rts delay slot.
 *   The outputs read the block at sp+12: `mov.w @(2,r3)` -> *arg3,
 *   `mov.b @(4,r2)` -> *arg2 and `mov.w @(6,r2)` -> *arg1, all zero-extended
 *   with `extu.w` / `extu.b`. */
extern void FUN_060b7a48(u8 *p);
extern u32 FUN_060b7a5a(u32 a, u8 *b, u8 *c);

u32 FUN_060bdbbc(u32 *out1, u32 *out2, u32 *out3)
{
    u8 frame[28];
    u8 *rec = frame + 12;
    u32 ret;

    *(u32 *)(frame + 4) = (u32)out1;
    *(u32 *)frame = (u32)out2;
    *(u32 *)(frame + 8) = (u32)out3;

    FUN_060b7a48(frame + 20);
    *(u8 *)(frame + 20) = 80;

    ret = FUN_060b7a5a(0, frame + 20, rec);

    *out3 = *(u16 *)(rec + 2);
    *out2 = (u32)*(u8 *)(rec + 4);
    *out1 = *(u16 *)(rec + 6);

    return ret;
}
