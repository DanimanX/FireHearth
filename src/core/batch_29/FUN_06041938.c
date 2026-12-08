/* ROM 0x06041938 */
// @func 0x06041938 DECOMPILED
#include "sh2.h"

/* Records a new value for table entry `arg1` when the entry is armed and the
 * value actually changed.
 *
 * Evidence:
 *   The entry address is built exactly like FUN_06041974's: `base + 24*arg1`
 *   with the product truncated through `extu.b` (`shll`, `add`, `shll2`,
 *   `shll`, `extu.b`) and pool 0x06041A30 = 0x060A6C10 (HIGH_WORK_RAM) as the
 *   base, so each entry is 0x18 bytes.
 *   `mov.b @(4,r14),r0` / `cmp/pz` skips everything when the flag byte is
 *   negative.
 *   `mov.w @r14,r1` is compared with the halfword argument saved at sp+0
 *   (`mov.w r5,@r15`); equal means nothing to do.
 *   `bsr 0x06041974` (FUN_06041974) is called with r4 = arg1 and no other
 *   register set up.
 *   The new value is stored at entry+2 and the flag byte entry+4 is set to 2
 *   (`mov #2,r0`). */
extern void FUN_06041974(u32 index);

void FUN_06041938(u32 index, u16 value)
{
    u8 *e = (u8 *)0x060A6C10 + (u8)(index * 24);

    if ((s8)e[4] >= 0 && *(u16 *)e != value) {
        FUN_06041974(index);
        *(u16 *)(e + 2) = value;
        e[4] = 2;
    }
}
