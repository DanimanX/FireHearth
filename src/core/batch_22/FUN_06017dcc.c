/* ROM 0x06017DCC */
// @func 0x06017DCC DECOMPILED
#include "sh2.h"

/* Guarded per-frame update: returns early unless the global enable at
 * 0x0609AB98 is clear, the object's word at +0xF0 is zero, the global word at
 * 0x060BFBCC is not 29, the object's word at +36 is zero and its byte at +12
 * is none of {17, 10, 11, 12, 13}.  Then it resolves the 36-byte record
 * selected by byte 0xFA, calls FUN_06017d86 on its first word, calls
 * FUN_060167f0(obj), and - if byte 0xFA is still zero - raises bit 15 of
 * 0x060A4854 and sets 0x0609AB0B = 1.
 *
 * Evidence (mov.w literals read from the image: 0x06017E96 = 0x00F0,
 * 0x06017E98 = 0x00FA):
 *   `mov.b @(12,r14)` is compared with `cmp/eq` against 17, 10, 11, 12, 13,
 *   each `bt` jumping to the epilogue.
 *   The record offset is `shll2`/`shll`/`add`/`shll2`/`exts.b` (x36) on the
 *   byte at obj+0xFA, then `mov.l @(r0,r4),r4` with
 *   pool 0x06017EA8 = 0x0609AB30 supplies r4 to the `bsr 0x6017D86` delay
 *   slot, i.e. FUN_06017d86(word at 0x0609AB30 + offset).
 *   `tst r0,r0` / `bt` on the bsr result.
 *   pool 0x06017EAC = 0x060167F0 is called with r4 = obj.
 *   `mov.w @r3,r1` / `or` with pool 0x06017EB4 = 0x00008000 / `mov.w r1,@r3`
 *   on pool 0x06017EB0 = 0x060A4854, then pool 0x06017EB8 = 0x0609AB0B is
 *   set to 1. */
extern u32 FUN_06017d86(u32 value);
extern void FUN_060167f0(u8 *obj);

#define G_0609AB98 (*(volatile u8 *)0x0609AB98)
#define G_060BFBCC (*(volatile u16 *)0x060BFBCC)
#define G_0609AB30 0x0609AB30u
#define G_060A4854 (*(volatile u16 *)0x060A4854)
#define G_0609AB0B (*(volatile u8 *)0x0609AB0B)

void FUN_06017dcc(u8 *obj)
{
    u8 kind = *(u8 *)(obj + 12);

    if (G_0609AB98 != 0)
        return;
    if (*(u32 *)(obj + 0x00F0) != 0)
        return;
    if (G_060BFBCC == 29)
        return;
    if (*(u32 *)(obj + 36) != 0)
        return;
    if (kind == 17 || kind == 10 || kind == 11 || kind == 12 || kind == 13)
        return;

    if (FUN_06017d86(sh2_rd32(G_0609AB30
                              + (s32)(s8)(u8)(*(u8 *)(obj + 0x00FA) * 36u))) == 0)
        return;

    FUN_060167f0(obj);

    if (*(u8 *)(obj + 0x00FA) != 0)
        return;

    G_060A4854 |= 0x8000;
    G_0609AB0B = 1;
}
