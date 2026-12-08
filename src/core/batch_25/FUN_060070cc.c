/* ROM 0x060070CC */
// @func 0x060070CC DECOMPILED
#include "sh2.h"

/* Two parallel 16-bit arrays in High Work RAM (pool literals 0x0608F8A8 and
 * 0x060900A8), addressed as bytes because the index is a word count. */
#define TAB_0608F8A8 ((u8 *)0x0608F8A8)
#define TAB_060900A8 ((u8 *)0x060900A8)

/* Exchanges bit 15 of two parallel 16-bit arrays.  Both arguments are scaled
 * by 16 (`shll2` twice) and the low bound is compared against `hi*16 + 16`
 * (`add #16,r5`), so a zero-width range still touches one word.  The loop
 * index r14 counts words while the byte offset r7 is 2*r14 (`shll` of the
 * scaled index, `add #2,r7` per pass); r14 is incremented at the top of the
 * body, so the first word touched is `lo*16 + 1`.  r6 = 0x7FFF comes from the
 * pool word at 0x06007120, and `add #1,r4` in the bt/s delay slot makes
 * r4 = 0x8000, i.e. the two halves are (x & 0x7FFF) | (y & 0x8000) for the
 * 0x060900A8 array and the mirror image for 0x0608F8A8. */
void FUN_060070cc(u32 lo, u32 hi)
{
    u32 i = lo * 16;
    u32 end = hi * 16 + 16;
    u32 off = i * 2;

    while (i < end) {
        u16 *p;
        u16 *q;
        u16 x;
        u16 y;

        i++;
        off += 2;
        p = (u16 *)(TAB_0608F8A8 + off);
        q = (u16 *)(TAB_060900A8 + off);
        x = *p;
        y = *q;
        *q = (u16)((y & 0x7FFF) | (x & 0x8000));
        *p = (u16)((x & 0x7FFF) | (y & 0x8000));
    }
}
