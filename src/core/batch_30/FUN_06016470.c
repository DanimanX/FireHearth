/* ROM 0x06016470 */
// @func 0x06016470 DECOMPILED
#include "sh2.h"

/* Advances a one-byte ring counter at 0x060BFC4A + entry.
 *   `r0 = *(u32 *)0x060A481C` then `mov.b @(12,r0),r0`, compared with 9:
 *   return when the mode byte is 9 (`bt/s`, whose delay slot loads the
 *   counter below).
 *   `mov.w @r2,r1` (0x060A4818) / `mov.w @r3,r0` (pool 0x0601658C =
 *   0x060BFBC6) / `extu.w` both / `tst r0,r1` / `bt`: return unless the
 *   mask overlaps.
 *   n = *(u8 *)0x060BFC30 (pool 0x06016580, loaded in the `bt/s` delay slot,
 *   so the load happens even when the mode check returns).
 *   e = 0x060BFC4A + (s8)(u8)(n * 10)   (`shll2`+`add`+`shll` then `exts.b`;
 *   pool 0x06016590 = 0x060BFC4A).
 *   v = (s8)*(u8 *)(e + 7); m = (s8)*(u8 *)(e + 6); v += 1;
 *   `cmp/ge r5,r4`: T = (v >= m); when T is false v stays, when T is true
 *   (`mov #0,r4`) v becomes 0.  Then `mov.b r0,@(7,r2)` stores the low byte
 *   back to e+7.  void. */
void FUN_06016470(void)
{
    u8 n;
    u32 e;
    s32 v, m;

    if (*(u8 *)(*(u32 *)0x060A481C + 12) == 9)
        return;
    n = *(u8 *)0x060BFC30;
    if ((*(u16 *)0x060A4818 & *(u16 *)0x060BFBC6) == 0)
        return;

    e = 0x060BFC4A + (s32)(s8)(u8)(n * 10);
    v = (s8)*(u8 *)(e + 7);
    m = (s8)*(u8 *)(e + 6);
    v = v + 1;
    if (v >= m)
        v = 0;
    *(u8 *)(e + 7) = (u8)v;
}
