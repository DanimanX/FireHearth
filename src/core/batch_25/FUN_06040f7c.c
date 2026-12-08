/* ROM 0x06040F7C */
// @func 0x06040F7C DECOMPILED
#include "sh2.h"

/* Head of the record area and its two shadow words (0x060A6968 / 0x060A6B48
 * / 0x060A6B4C are the pool literals 0x060A6968, 0x060A6B48 and 0x060A6B4C).
 * The two mov.w pool words are 0x00A0 at 0x06041028 (record stride) and
 * 0x009C at 0x06041026 (byte field). */
#define W_060A1432 (*(u16 *)0x060A1432)
#define W_060A6B48 (*(u32 *)0x060A6B48)
#define W_060A6B4C (*(u32 *)0x060A6B4C)
#define TAB_060A6968 ((u8 *)0x060A6968)

/* Resets three 0xA0-byte records and bumps the counter at 0x060A1432 by 24.
 * The counter is copied zero-extended (`extu.w`) into the word at
 * 0x060A6B48 first; each record gets a zero word at +0, 0xFFFF at +8, zero at
 * +22 and a zero byte at +0x9C, then the pointer advances by 0xA0.  r6 counts
 * the three iterations down to zero (tst/bf).  The final store of r4 (=0)
 * into 0x060A6B4C sits in the rts delay slot. */
void FUN_06040f7c(void)
{
    u8 *p = TAB_060A6968;
    s32 i;

    W_060A6B48 = (u32)W_060A1432;
    W_060A1432 = (u16)((s16)W_060A1432 + 24);
    for (i = 3; i != 0; i--) {
        *(u32 *)p = 0;
        *(u16 *)(p + 8) = 0xFFFF;
        *(u16 *)(p + 22) = 0;
        *(u8 *)(p + 0x9C) = 0;
        p += 0xA0;
    }
    W_060A6B4C = 0;
}
