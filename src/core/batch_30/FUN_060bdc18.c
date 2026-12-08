/* ROM 0x060BDC18 */
// @func 0x060BDC18 DECOMPILED
#include "sh2.h"

/* Sends a one-byte command and returns a half-word answer.
 *   frame: `add #-24,r15`, sp+0 = arg2 (the output pointer), sp+4 = arg1.
 *   FUN_060B7A48(sp+16): pool 0x060BDC60, `add #16,r4` in the jsr delay slot.
 *   *(u8 *)(sp+16) = 81;               (`mov #81,r3` / `mov.b r3,@r2`)
 *   *(u8 *)(sp+20) = (u8)arg1;         (`mov.l @(4,r15),r3` / `extu.b` /
 *                                       `mov.b r0,@(4,r2)`)
 *   r = FUN_060B7A5A(0, sp+16, sp+8):  (pool 0x060BDC64, r4 = 0 in the delay
 *                                       slot, r6 = sp+8)
 *   *(u32 *)arg2 = *(u16 *)(sp+14);    (r3 = sp+8, `mov.w @(6,r3),r0` /
 *                                       `extu.w`; `mov.l @r15,r2` is arg2)
 *   returns r (`mov r4,r0` in the `rts` delay slot). */
extern void FUN_060b7a48(u32 p);
extern u32 FUN_060b7a5a(u32 a, u32 b, u32 c);

u32 FUN_060bdc18(u32 a, u32 *out)
{
    u32 buf32[6];              /* 24 bytes, word aligned */
    u8 *buf = (u8 *)buf32;
    u32 r;

    *(u32 *)(buf + 4) = a;
    *(u32 *)buf = (u32)out;

    FUN_060b7a48((u32)(buf + 16));
    *(u8 *)(buf + 16) = 81;
    *(u8 *)(buf + 20) = (u8)a;

    r = FUN_060b7a5a(0, (u32)(buf + 16), (u32)(buf + 8));

    *out = *(u16 *)(buf + 14);
    return r;
}
