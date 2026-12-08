/* ROM 0x060054A0 */
// @func 0x060054A0 DECOMPILED
#include "sh2.h"

/* Fatal-error check between two byte tables, copied from the pattern used by
 * FUN_06009166: the two pool constants 0x06042E00 / 0x06042E04 are the
 * deliberate `bra <self>` spin traps (see src/core/batch_00/FUN_06042e00.c),
 * so the interesting part is only *when* they are entered.
 *
 *   off = (s8)(index * 20)   ; shll2/add/shll2 then exts.b
 *   if (tbl1[off] >= tbl2[index]) { trap; trap; }
 *
 * tbl1 is the byte at 0x060A1379 + off (`mov.b @(r0,r2),r1`, r0 = pool
 * 0x060A1379), tbl2 the byte at 0x06056A50 + index (`mov.b @(r0,r4),r3`, r0 =
 * pool 0x06056A50).  `cmp/ge r3,r1` is T = (r1 >= r3) and `bf` leaves the
 * routine when it is false, so the traps run on tbl1 >= tbl2.
 *
 * The one word pushed before `jsr` (0x060A7218, pool 0x060054E8) is dead: the
 * trap reads no argument and never returns. */
#define G_060A1379 0x060A1379u
#define G_06056A50 0x06056A50u

extern void FUN_06042e00(void);
extern void FUN_06042e04(void);

void FUN_060054a0(u32 index)
{
    s8 off = (s8)(index * 20);
    s32 a = *(volatile u8 *)(G_060A1379 + off);
    s32 b = *(volatile u8 *)(G_06056A50 + index);

    if (a >= b) {
        FUN_06042e00();
        FUN_06042e04();
    }
}
