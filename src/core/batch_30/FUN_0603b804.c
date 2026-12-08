/* ROM 0x0603B804 */
// @func 0x0603B804 DECOMPILED
#include "sh2.h"

/* Copies a 216-byte coordinate table onto the stack, picks one entry and
 * reports it through FUN_0603C60C.
 *   `mov.w 0x0603B8F2,r0` = 0xFF24 (-220) / `add r0,r15`: a 220-byte frame.
 *   FUN_06055CF4(216, sp+4, 0x060A92EC): pools 0x0603B8FC (source) and
 *   0x0603B900; the helper takes its count in r0 (`mov.w 0x0603B8F4,r0` =
 *   216), destination in r1 and source in r2, and preserves r4.  (Plain C
 *   cannot place arguments in r0/r1/r2 and will use r4-r6; the C-level
 *   meaning is exact, the register setup is a codegen loss.)
 *   The word at sp (`mov.w @r14,r1` / `mov.w r1,@r15`) keeps the current
 *   value of 0x060A4CFC (pool 0x0603B904).
 *   `extu.w r4,r5`: the argument is used as a 16-bit index.
 *   When it is non-zero:
 *       off = (u8)((u8)old * 12)      (byte at sp+1 = low byte of `old`,
 *                                      `shll`+`add`+`shll2`, `extu.b`)
 *       v   = *(u16 *)(sp+4 + off + ((u16)arg - 1)*2)
 *       *(u16 *)0x060A4CFC = v
 *   Finally FUN_0603C60C(old, *(u16 *)0x060A4CFC): r4 = `mov.w @r15,r4`,
 *   r5 = `mov.w @r14,r5` in the `bsr` delay slot.  `add #220,r15` at the
 *   end (`mov.w 0x0603B8F6,r1` = 0x00DC).  void. */
extern void FUN_06055cf4(u32 count, u32 dst, u32 src);
extern void FUN_0603c60c(s32 old, s32 new);

void FUN_0603b804(u32 a)
{
    u32 buf[54];              /* 216 bytes, 4-byte aligned like sp+4 */
    u8 *b = (u8 *)buf;
    u16 old;
    u32 off;

    FUN_06055cf4(216, (u32)buf, 0x060A92EC);
    old = *(u16 *)0x060A4CFC;
    if ((u16)a != 0) {
        off = (u8)((u8)old * 12);
        *(u16 *)0x060A4CFC =
            *(u16 *)(b + off + (((u16)a - 1) << 1));
    }
    FUN_0603c60c((s16)old, (s16)*(u16 *)0x060A4CFC);
}
