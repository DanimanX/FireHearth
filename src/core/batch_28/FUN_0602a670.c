/* ROM 0x0602A670 */
// @func 0x0602A670 DECOMPILED
#include "sh2.h"

/* Flushes the six-word channel record at 0x060A4788.
 *
 * The record is {src0, src1, dst0, dst1, len0, len1} (offsets 0/4/8/12/16/20).
 * If both length words are zero nothing happens.  When the two source words
 * are equal only the first channel runs, and only if either its length is
 * non-zero or the halfword flag at 0x060A4784 (the word literal 0x0A90 is
 * added to 0x060A3CF4, which lands exactly there) is non-zero; when they
 * differ both channels run, each guarded by its own length.  Each transfer is
 * FUN_060a9b60(source, destination, length).  Afterwards both length words
 * are cleared (the instruction order is +20 first, then +16) and the function
 * returns.  The tail block at 0x0602A6E4 is shared by all three paths and
 * lies 12 bytes past the declared symbol size. */
extern void FUN_060a9b60(u32 src, u32 dst, u32 len);

#define G_060A4788 ((volatile u32 *)0x060A4788)
#define G_060A4784 (*(const volatile u16 *)0x060A4784)

void FUN_0602a670(void)
{
    if (G_060A4788[4] == 0 && G_060A4788[5] == 0)
        return;

    if (G_060A4788[0] == G_060A4788[1]) {
        if (G_060A4788[4] != 0)
            FUN_060a9b60(G_060A4788[0], G_060A4788[2], G_060A4788[4]);
        else if (G_060A4784 != 0)
            FUN_060a9b60(G_060A4788[1], G_060A4788[3], G_060A4788[5]);
    } else {
        if (G_060A4788[4] != 0)
            FUN_060a9b60(G_060A4788[0], G_060A4788[2], G_060A4788[4]);
        if (G_060A4788[5] != 0)
            FUN_060a9b60(G_060A4788[1], G_060A4788[3], G_060A4788[5]);
    }

    G_060A4788[5] = 0;
    G_060A4788[4] = 0;
}
