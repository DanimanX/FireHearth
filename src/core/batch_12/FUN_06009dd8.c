/* ROM 0x06009DD8 */
// @func 0x06009DD8 DECOMPILED
#include "sh2.h"

extern void FUN_06007ac8(u32 start, u32 count, u32 src);

/* Copies one of two 16-entry colour tables into the 0x0608F0A8 table when
 * the "active" word at 0x060908F8 is non-zero and bit 0 of the flags at
 * 0x060A1448 selects which table:
 *   mov.l @(pool),r6 -> 0x06057CEC when bit 0 is clear,
 *   0x06057CCC when it is set.
 *   tail: mov.w 0x06009ED4 -> 0x02F0 (start), mov #16,r5 (count),
 *         mov.l 0x06009EE0 -> 0x06007AC8 ; jmp @r3
 * Symbol size 0x28 ends at the pool 0x06009DF8..0x06009E03; the tail lives
 * at 0x06009E04..0x06009E11 (after the pool) and is reached by the bt/bra
 * pair at 0x06009DE8/0x06009DEE.
 * 0x06009ED4/0x06009EDC/0x06009EE0 are constant-pool words of the original
 * unit: 0x02F0 (start), 0x06057CEC / 0x06057CCC (the two colour tables) and
 * 0x06007AC8 (FUN_06007ac8), so they appear here as plain constants. */
void FUN_06009dd8(void)
{
    if (*(volatile u16 *)0x060908F8 == 0)
        return;

    FUN_06007ac8(0x02F0, 0x10,
                 (*(volatile u32 *)0x060A1448 & 1) == 0
                     ? 0x06057CEC
                     : 0x06057CCC);
}
