/* ROM 0x06004490 */
// @func 0x06004490 DECOMPILED
#include "sh2.h"

extern void mkr_soft_reset(void);

/* Test-then-tail-call. The mask 0xF0 is loaded from the literal pool as a word
 * (`mov.w 0x60044a2,r4` = 0x00F0); the 16-bit value at 0x060A13D0 is
 * zero-extended, ANDed with it and compared for equality, so the branch is
 * taken only when all four high nibble bits are set. The taken path is `bt`
 * straight to the *entry* of mkr_soft_reset (0x18A bytes), i.e. a conditional
 * tail call; the not-taken path returns immediately. What 0x060A13D0 tracks is
 * unknown. */
#define G_060A13D0 (*(volatile u16 *)0x060A13D0)

void FUN_06004490(void)
{
    if ((G_060A13D0 & 0xF0u) == 0xF0u) {
        mkr_soft_reset();
    }
}
