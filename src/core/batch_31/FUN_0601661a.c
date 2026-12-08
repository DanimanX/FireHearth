/* ROM 0x0601661A */
// @func 0x0601661A DECOMPILED
#include "sh2.h"

extern void FUN_06016854(u32 p);

/* Selects a state byte from the table at 0x060BFC4A and tail-jumps when the
 * entry is live.
 *   v   = (s8)obj[251]                  (pool 0x060166F4 = 0x000000FB; `mov.b`
 *                                       sign-extends, then shll2 + add + shll
 *                                       give v * 10, `exts.b` keeps the low
 *                                       byte as a signed offset)
 *   e   = 0x060BFC4A + v * 10           (pool 0x06016710)
 *   obj[13] = e[9] != 0 ? 13 : 1        (`tst` / `bt`; 13 is a `mov #13`
 *                                       immediate, 1 comes from `mov #1`)
 *   obj[14] = 0
 *   The byte at 251 is read a second time, the 10-byte record rebuilt and
 *   e[9] tested again; when it is non-zero the routine tail-jumps to
 *   FUN_06016854 with the record still in r4 (`bra` with a `nop` delay slot).
 *   When it is zero it simply returns. */
void FUN_0601661a(u8 *obj)
{
    s32 v = (s8)obj[251];
    u8 *e = (u8 *)(0x060BFC4Au + (u32)(s8)(v * 10));

    obj[13] = (u8)((e[9] != 0) ? 13 : 1);
    obj[14] = 0;

    v = (s8)obj[251];
    e = (u8 *)(0x060BFC4Au + (u32)(s8)(v * 10));
    if (e[9] != 0)
        FUN_06016854((u32)obj);
}
