/* ROM 0x0602559E */
// @func 0x0602559E DECOMPILED
#include "sh2.h"

/* Clears two status bits of a sub-record and re-dispatches it.
 *   q = arg + 20: the first call is `jsr @r3` on pool 0x06025614 =
 *   FUN_0602345A with `add #20,r4` in the delay slot.
 *   Then two read-modify-writes of the word at q + 108 (`mov #108,r0` and
 *   `mov.w @(r0,r4)`, the @(R0,Rn) form is not scaled):
 *       w &= 0x0000FFFE     (pool 0x0602561C)
 *       w &= 0x0000FFFB     (pool 0x06025620)
 *   (kept as two separate stores, as in the ROM).
 *   Then FUN_0600AFFC(q) (pool 0x06025628) with `add #20,r4` in the delay
 *   slot, and a tail call `jmp @r3` to FUN_0600B006 (pool 0x06025630) with
 *   r4 = q and r5 = 0x060A7B50 (pool 0x0602562C); `mov.l @r15+,r14` is the
 *   delay slot.  void. */
extern u32 FUN_0602345a(u32 p);
extern u32 FUN_0600affc(u32 p);
extern u32 FUN_0600b006(u32 p, u32 q);

void FUN_0602559e(u32 p)
{
    u32 q = p + 20;

    FUN_0602345a(q);
    *(u16 *)(q + 108) = *(u16 *)(q + 108) & 0xFFFE;
    *(u16 *)(q + 108) = *(u16 *)(q + 108) & 0xFFFB;
    FUN_0600affc(q);
    FUN_0600b006(q, 0x060A7B50);
}
