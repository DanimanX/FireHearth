/* ROM 0x0603D6D8 */
// @func 0x0603D6D8 DECOMPILED
#include "sh2.h"

/* FUN_0603BDBC(dst, attr, size) -- the same callee used by
 * src/core/batch_13/FUN_0603d7ac.c and src/core/batch_13/FUN_0603d7d4.c. */
extern void FUN_0603bdbc(u32 a0, u32 a1, s32 a2);

#define G_060A4D0A (*(volatile u8 *)0x060A4D0A)
#define G_06074892 (*(volatile u16 *)0x06074892)

/* Draws one of five table entries, cycling once every eight frames.
 *
 * A 10-byte block is copied from 0x060A946C (two `mov.l` pairs) and
 * 0x060A9474 (one `mov.w`) into the middle of the frame at sp+8; the two
 * halfwords at sp+0 and sp+4 keep the first and third argument
 * (`mov.w r4,@r15`, `mov.w r0,@(4,r15)` with r0 = r6).
 *
 * When the low three bits of 0x060A4D0A are clear (`tst #7,r0`) the counter
 * at 0x06074892 is bumped and wraps past 4 back to 0 (`cmp/gt` against
 * `mov #4,r1`, i.e. values 0..4).
 *
 * The table index is the counter (`extu.w`, doubled) and the word is loaded
 * with `mov.w`, i.e. sign-extended. The call is
 *   FUN_0603bdbc((s16)a + (s16)c, b, (s16)table[i])
 * -- r4 comes from `mov.w @r15,r4` plus `add r0,r4` in the `jsr` delay slot
 * (both operands sign-extended), r5 is the second argument, which the body
 * never touches and simply forwards, and r6 is the table word. */
void FUN_0603d6d8(s16 a, u32 b, s16 c)
{
    u32 tbl[4];
    u8 *t = (u8 *)tbl;
    u16 cnt;

    *(volatile u32 *)(t + 0) = *(volatile u32 *)0x060A946C;
    *(volatile u32 *)(t + 4) = *(volatile u32 *)0x060A9470;
    *(volatile u16 *)(t + 8) = *(volatile u16 *)0x060A9474;

    if ((G_060A4D0A & 7) == 0) {
        cnt = (u16)(G_06074892 + 1);
        G_06074892 = cnt;
        if (cnt > 4)
            G_06074892 = 0;
    }

    cnt = G_06074892;

    FUN_0603bdbc((u32)((s32)a + (s32)c), b,
                 (s32)(s16)*(volatile u16 *)(t + (u32)cnt * 2));
}
