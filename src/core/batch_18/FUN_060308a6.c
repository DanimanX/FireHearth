/* ROM 0x060308A6 */
// @func 0x060308A6 DECOMPILED
#include "sh2.h"

extern void FUN_060afdce(u32 id, void *arg);
extern void FUN_06030abc(void);
extern void FUN_06030b98(s32 value);

/* Queues two 4-byte packets through FUN_060afdce, advancing a cursor between
 * them.
 *
 *   0x060308A6..0x060308BA: r0 = r5; sp -= 4; *(u16 *)sp = (u16)r4;
 *   *(u16 *)(sp+2) = (u16)r0; then FUN_060afdce(0x03BF, sp) -- the id comes
 *   from the pool word at 0x06030980 (`mov.w`, value 0x03BF) and r5 = sp.
 *   0x060308BC: FUN_06030abc() (bsr, nop delay).
 *   Cursor step, 0x060308C0..0x060308F6:
 *     lim = (s16)*(u16 *)0x060A48C6  (`mov.w @r3,r4` then `exts.w r4,r6`);
 *     cur = *(u16 *)(0x060A48D2 + 2);
 *     if (lim > cur)      cur = cur + 1, stored, FUN_06030b98(old cur) --
 *                         `add #-1,r0` after the store keeps the old value in
 *                         r0, and `mov r0,r4` is the `bsr` delay slot;
 *     else if (lim < cur) cur = cur - 1, stored, FUN_06030b98(old cur) --
 *                         `add #1,r0` after the store restores it;
 *     else                FUN_06030b98(r4) with r4 still holding the
 *                         zero-extended 0x060A48C6 halfword (`bsr` + nop).
 *   Then 0x060308EE path rewrites the cursor: *(u16 *)(0x060A48D2 + 2) =
 *   *(u16 *)0x060A48C6.
 *   0x060308F8..0x06030908: the third slot pair is zeroed (`mov.w r4,@r15`
 *   with r4 = 0 and `mov.w r0,@(2,r15)`) and FUN_060afdce(0x03BF, sp) is
 *   called again with the same id.
 * The three comparisons are signed (`cmp/gt` / `cmp/ge`), hence the (s16) and
 * (s32) casts.  r0 is never set for the return value and both arguments are
 * only narrowed to halfwords, so the signature is (u32, u32) -> void. */
#define G_060A48C6 (*(volatile u16 *)0x060A48C6)
#define G_060A48D4 (*(volatile u16 *)0x060A48D4)

void FUN_060308a6(u32 a, u32 b)
{
    u16 pkt[2];

    pkt[0] = (u16)a;                        /* mov.w r4,@r15   */
    pkt[1] = (u16)b;                        /* mov.w r0,@(2,r15) */
    FUN_060afdce(0x03BFu, pkt);             /* jsr @r3, r5 = sp */

    FUN_06030abc();                         /* bsr 0x06030ABC */

    {
        s16 lim = (s16)G_060A48C6;          /* exts.w r4,r6 */
        s32 cur = (s32)G_060A48D4;

        if (lim > cur) {
            G_060A48D4 = (u16)(cur + 1);
            FUN_06030b98(cur);              /* r0 = old cur */
        } else if (lim < cur) {
            G_060A48D4 = (u16)(cur - 1);
            FUN_06030b98(cur);              /* r0 = old cur */
        } else {
            FUN_06030b98((s32)G_060A48C6);  /* r4 = the halfword */
            G_060A48D4 = G_060A48C6;        /* 0x060308F2..0x060308F6:
                                             * the cursor is rewritten
                                             * with the same value */
        }
    }

    pkt[0] = 0;                             /* mov.w r4,@r15, r4 = 0 */
    pkt[1] = 0;                             /* mov.w r0,@(2,r15)    */
    FUN_060afdce(0x03BFu, pkt);
}
