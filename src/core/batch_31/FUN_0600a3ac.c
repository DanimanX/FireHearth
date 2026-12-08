/* ROM 0x0600A3AC */
// @func 0x0600A3AC DECOMPILED
#include "sh2.h"

extern u32 FUN_0605591c(u32 ctl, u8 *p);
extern void FUN_06007ffc(u32 p);

/* Per-frame update of an object record.
 *
 *   p = *(u32 *)(obj + 188)                     (pool 0x0600A464 = 0x000000BC)
 *   if (p != 0) {
 *       if (FUN_0605591C(ctl = 2, p + 6) == 1)  (pool 0x0600A468, r1 = 2,
 *                                                r2 = p + 6 -- the helper
 *                                                takes its arguments in r1/r2)
 *           FUN_06007FFC(obj);                  (pool 0x0600A46C, r4 = obj in
 *                                                the jsr delay slot)
 *   }
 *   flag = *(u16 *)(obj + 130)                  (pool 0x0600A466 = 0x00000082,
 *                                                `mov.w @(r0,r14)` + extu.w)
 *   if (!(flag & 2)) {                          (`tst #2` / `bf`)
 *       n = *(s16 *)(obj + 18) - 1;  *(s16 *)(obj + 18) = n;
 *       if (n < 0) *(s16 *)(obj + 18) = 0;      (`bra` delay slot stores 0)
 *       return 0;                               (both paths converge on the
 *                                                0x0600A402 epilogue)
 *   }
 *   if (*(u16 *)(obj + 18) != 0) return 0;      (`tst r0,r0` / `bf`)
 *   *(u16 *)(obj + 130) &= 0xFFFB;              (pool 0x0600A470 = 0x0000FFFB,
 *                                                `and` with the zero-extended
 *                                                literal, then `mov.w`)
 *   return 1;
 *
 * FUN_0605591C is the ROM's signed-byte shift helper and reads r1 (control,
 * high byte = left count, low byte = 8 - right count) and r2 (byte pointer)
 * rather than r4/r5; plain C cannot place arguments there, so the call below
 * states the two arguments in the order the helper reads them. */
s32 FUN_0600a3ac(u8 *obj)
{
    u8 *p = (u8 *)*(u32 *)(obj + 188);

    if (p != 0) {
        if (FUN_0605591c(2, (u8 *)(p + 6)) == 1)
            FUN_06007ffc((u32)obj);
    }

    if ((*(u16 *)(obj + 130) & 2) == 0) {
        s16 n = (s16)(*(u16 *)(obj + 18) - 1);

        *(u16 *)(obj + 18) = (u16)n;
        if (n < 0)
            *(u16 *)(obj + 18) = 0;
        return 0;
    }

    if (*(u16 *)(obj + 18) != 0)
        return 0;

    *(u16 *)(obj + 130) &= 0xFFFB;
    return 1;
}
