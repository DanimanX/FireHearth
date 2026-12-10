/* ROM 0x0603BAB2 */
// @func 0x0603BAB2 DECOMPILED
#include "sh2.h"

extern void FUN_0603bdbc(u32 a, u32 b, u32 c);
extern void FUN_0603d6d8(u32 a, u32 b, u32 c);

/* Sends the two halfwords of record `idx` of the table at 0x060A93E4 to
 * FUN_0603bdbc and then to FUN_0603d6d8, with a size selector that differs
 * for index 5.
 *
 *   Frame: sp -= 28, then six words (24 bytes) are copied from 0x060A93E4 into
 *   sp+4 with six `mov.l @(o,r3)` / `mov.l r1,@(o,r2)` pairs, so the local
 *   array is 6 u32 at sp+4.
 *   r13 = sp+4; r5 = (u16)r4 * 4 + r13 (`extu.w r14,r5` / `shll2` / `add`),
 *   so a record is 4 bytes and the index is a halfword.
 *   *(u32 *)sp keeps the record pointer; r4 = *(u16 *)record (the first
 *   halfword), r5 = *(u16 *)(record + 2); r6 = 26 (`mov #26,r6` set before the
 *   frame).  First call: FUN_0603bdbc(hw0, hw1, 26).
 *   Then `extu.w r14,r0` / `cmp/eq #5` / `bf/s`: the `mov #40,r6` in the
 *   branch delay slot always runs, and only the equal path overwrites r6 with
 *   the pool halfword at 0x0603BB60 (0x0088), so the second call uses 40 for
 *   every index but 5, which uses 0x0088.
 *   Second call: FUN_0603d6d8(hw0, hw1, r6) -- `jsr @r3` with the record
 *   pointer reloaded from the stack and the two halfwords re-read.
 * r0 is never set for the return value, so the routine is void. */
#define TBL_060A93E4_AT(o) (*(u32 *)(0x060A93E4u + (o)))

void FUN_0603bab2(u16 index)
{
    union {
        u32 w[6];
        u16 h[12];
    } t;
    u16 *rec;
    u32 code;

    t.w[0] = TBL_060A93E4_AT(0);
    t.w[1] = TBL_060A93E4_AT(4);
    t.w[2] = TBL_060A93E4_AT(8);
    t.w[3] = TBL_060A93E4_AT(12);
    t.w[4] = TBL_060A93E4_AT(16);
    t.w[5] = TBL_060A93E4_AT(20);

    rec = &t.h[(u32)index << 1];            /* r5 = sp+4 + idx*4 */

    FUN_0603bdbc(rec[0], rec[1], 26);       /* mov #26,r6 */

    code = 40;                              /* bf/s delay slot */
    if (index == 5u)                        /* cmp/eq #5,r0    */
        code = *(volatile u16 *)0x0603BB60u; /* mov.w 0x603bb60,r6 */

    FUN_0603d6d8(rec[0], rec[1], code);
}
