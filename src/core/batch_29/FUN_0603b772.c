/* ROM 0x0603B772 */
// @func 0x0603B772 DECOMPILED
#include "sh2.h"

/* Looks up table entry `arg & 0xFFFF` in a 72-byte block filled by
 * FUN_06055cf4 and passes its two halfwords plus one of four halfwords
 * selected by a rotating counter to FUN_0603bdbc.
 *
 * Evidence:
 *   The frame is 88 bytes (`add #-88,r15`).
 *   The argument is kept as a halfword at sp+0 (`mov.w r4,@r15`).
 *   pool 0x0603B7F4 = 0x06055CF4 is called with r1 = sp+16 (`mov r15,r1;
 *   add #16,r1`) and r0 = 72 (`mov #72,r0` in the jsr delay slot), source
 *   r2 = pool 0x0603B7F0 = 0x060A929C: the helper copies 72 bytes there.  It
 *   reads its length in r0, the destination in r1 and the source in r2, a
 *   convention plain C cannot express, so the C-level order is (count, dst,
 *   src).
 *   pool 0x0603B7F8 = 0x060A92E4 is copied as two longwords to sp+8 and
 *   sp+12 (`mov.l @r1` / `mov.l @(4,r1)`), i.e. the four entry halfwords.
 *   pool 0x0603B800 = 0x060A4D0A gates the rotation on `tst #7`: when the
 *   low three bits are clear, pool 0x0603B7FC = 0x06074890 is incremented
 *   (halfword) and wrapped to 0 when it exceeds 3 (`cmp/gt` against 3).
 *   The entry address is sp+16+4*arg (`extu.w`, `shll2`), the selector
 *   halfword is sp+8+2*index (`extu.w`, `shll`) and `bsr 0x0603BDBC`
 *   (FUN_0603bdbc) receives r4 = entry[0], r5 = entry[1] (delivered as
 *   `mov.w @r4,r4` in the bsr delay slot) and r6 = the selector halfword.
 *   r0 is not touched after the bsr, so its result is returned. */
extern void FUN_06055cf4(u32 count, u8 *dst, u8 *src);
extern u32 FUN_0603bdbc(u32 a, u32 b, u32 c);

u32 FUN_0603b772(u32 which)
{
    u8 frame[88];
    u16 *sel = (u16 *)frame;              /* sp+0  */
    u16 *tbl = (u16 *)(frame + 8);        /* sp+8  : four halfwords */
    u8 *p;
    u32 idx;

    *sel = (u16)which;

    FUN_06055cf4(72, frame + 16, (u8 *)0x060A929C);

    *(u32 *)(frame + 8) = *(u32 *)0x060A92E4;
    *(u32 *)(frame + 12) = *(u32 *)(0x060A92E4 + 4);

    if ((*(u8 *)0x060A4D0A & 7) == 0) {
        u16 c = (u16)(*(u16 *)0x06074890 + 1);

        *(u16 *)0x06074890 = c;
        if (c > 3)
            *(u16 *)0x06074890 = 0;
    }

    idx = *(u16 *)0x06074890;
    p = frame + 16 + 4 * (which & 0xFFFF);

    return FUN_0603bdbc(*(u16 *)p, *(u16 *)(p + 2), tbl[idx]);
}
