/* ROM 0x060B22E6 */
// @func 0x060B22E6 DECOMPILED
#include "sh2.h"

/* Builds a small message record on the stack and dispatches it.
 *   `add #-28,r15` frame; `mov.l r4,@(8,r15)` and `mov.l r5,@(4,r15)` keep
 *   both arguments (they are read again after the calls).
 *   FUN_060B7A48(sp+20): pool 0x060B232C, `add #20,r4` in the jsr delay
 *   slot; it copies an 8-byte template into sp+20.
 *   Then:
 *     *(u8 *)(sp+20) = 115;             (`mov #115,r3` / `mov.b r3,@r2`)
 *     *(u32 *)(sp+24) = arg1;           (`mov.l @(8,r15),r3`)
 *     *(u8 *)(sp+24) = 0;               (`mov.b r0,@(4,r3)` with r0 = 0,
 *                                        zeroes the most significant byte)
 *   FUN_060B7A5A(0, sp+20, sp+12): pool 0x060B2330; r4 = 0 in the delay slot
 *   (`mov r0,r4` just after `mov #0,r0`), r5 = sp+20, r6 = sp+12.
 *   Its result, when non-zero, is returned (`rts` delay `mov r4,r0`).
 *   Otherwise:
 *     v = *(u32 *)(sp+12) & 0x00FFFFFF;  (pool 0x060B239C)
 *     *(u32 *)sp = v;
 *     return FUN_060B7878(v, arg2);      (pool 0x060B23A0, r5 = sp+4,
 *                                         r4 = v in the delay slot)
 *   FUN_060B7878 only takes r4 and r5: it saves r5 and clobbers r6, so the
 *   stale r6 = sp+12 is not a third argument.
 * Note: config/symbols.txt gives this function 96 bytes, which stops at
 * 0x060B2346; the pool at 0x060B232C and the second call at 0x060B2346 are
 * part of it, the `rts` is at 0x060B2350. */
extern void FUN_060b7a48(u32 p);
extern u32 FUN_060b7a5a(u32 a, u32 b, u32 c);
extern u32 FUN_060b7878(u32 a, u32 b);

u32 FUN_060b22e6(u32 a, u32 b)
{
    u32 buf32[7];              /* 28 bytes, word aligned */
    u8 *buf = (u8 *)buf32;
    u32 r;

    *(u32 *)(buf + 8) = a;
    *(u32 *)(buf + 4) = b;

    FUN_060b7a48((u32)(buf + 20));
    *(u8 *)(buf + 20) = 115;
    *(u32 *)(buf + 24) = a;
    *(u8 *)(buf + 24) = 0;

    r = FUN_060b7a5a(0, (u32)(buf + 20), (u32)(buf + 12));
    if (r != 0)
        return r;

    r = *(u32 *)(buf + 12) & 0x00FFFFFF;
    *(u32 *)buf = r;
    return FUN_060b7878(r, b);
}
