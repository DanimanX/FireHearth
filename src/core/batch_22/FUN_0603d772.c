/* ROM 0x0603D772 */
// @func 0x0603D772 DECOMPILED
#include "sh2.h"

/* Toggles the work flag at 0x06074896 (when the low nibble of 0x060A4D0A is
 * clear) and returns FUN_0603bdbc applied to the flag plus a base of 49, or 55
 * when 0x060A4CF8 holds 2.
 *
 * Evidence:
 *   r6 = 0 and r13 = r6; pool 0x0603D924 = 0x060A4CF8 is read with `mov.w`,
 *   compared with 2 and, in the `bf/s` delay slot, r13 is copied from r6;
 *   when the comparison matched, `mov #6,r13` gives the +6 base.
 *   pool 0x0603D918 = 0x060A4D0A is read with `mov.b` + `extu.b` and tested
 *   with `tst #15` - the flag is only updated when the nibble is zero.
 *   pool 0x0603D928 = 0x06074896: `mov.w @r14,r2` / `tst` / `bf` stores 0 when
 *   the word is non-zero, otherwise 1 is stored in the `bra` delay slot.
 *   `mov.w @r14,r6` reloads the (possibly updated) word, `add r13,r6`, `add
 *   #49,r6`, then pool 0x0603D91C = 0x0603BDBC is reached with `jmp @r3` and
 *   `mov.l @r15+,r14` in the delay slot - a tail call returning its result. */
extern u32 FUN_0603bdbc(u32 value);

#define G_060A4CF8 (*(volatile s16 *)0x060A4CF8)
#define G_060A4D0A (*(volatile u8 *)0x060A4D0A)
#define G_06074896 (*(volatile s16 *)0x06074896)

u32 FUN_0603d772(void)
{
    s32 base = 0;

    if (G_060A4CF8 == 2)
        base = 6;

    if ((G_060A4D0A & 15) == 0) {
        if (G_06074896 != 0)
            G_06074896 = 0;
        else
            G_06074896 = 1;
    }

    return FUN_0603bdbc((u32)(G_06074896 + base + 49));
}
