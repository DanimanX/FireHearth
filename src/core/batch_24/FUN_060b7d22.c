/* ROM 0x060B7D22 */
// @func 0x060B7D22 NON_MATCHING
#include "sh2.h"

extern void FUN_060b7f8e(u32 spot);
/* FUN_060564AC is the 4-byte-at-a-time copy at 0x060564AC; it reads its
 * pointers from **r0** (destination) and **r1** (source), like FUN_06055d2c.
 * See FUN_06056368 for the same loss: C cannot choose r0/r1 for arguments. */
extern void FUN_060564ac(u32 dst, u32 src);

#define G_060C556C (*(u32 *)0x060C556C)

/* Scans the 32 dwords at 0x060C567C..0x060C56FC and notifies every slot whose
 * bit is set in the global mask word at 0x060C556C:
 *
 *   for (p = 0x060C567C, spot = 0x060C4758; p < 0x060C56FC; p++, spot += 4)
 *       if ((*p & G_060C556C) != 0) FUN_060b7f8e(spot);
 *   G_060C556C = 0;                      (stored in the final jsr delay slot)
 *   FUN_060564ac(0x060C554C, 0x060C58F0);(r0 = 0x060C554C, r1 = 0x060C58F0,
 *                                         r2 = 0, then a tail-style call)
 * `cmp/hs r10,r14` makes the loop bound unsigned, and both the slot pointer and
 * the notification base advance by 4 in the `bf/s` delay slot. */
void FUN_060b7d22(void)
{
    u32 *p = (u32 *)0x060C567C;
    u32 spot = 0x060C4758;

    for (; p < (u32 *)0x060C56FC; p++, spot += 4) {
        if ((*p & G_060C556C) != 0)
            FUN_060b7f8e(spot);
    }

    G_060C556C = 0;

    FUN_060564ac(0x060C554C, 0x060C58F0);
}
