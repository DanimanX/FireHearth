/* ROM 0x06056740 */
// @func 0x06056740 NON_MATCHING
#include "sh2.h"

/* 4-byte-at-a-time strcpy.
 *
 * NOTE ON THE SYMBOL BOUNDARY: this routine's real entry is 0x0605673C, four
 * bytes before the address in config/symbols.txt.  The bytes at 0x0605673C
 * are `2F36 2F46` = `mov.l r3,@-r15` / `mov.l r4,@-r15`, and the epilogue at
 * 0x06056798 pops exactly r6, r5, r4 and r3 (`mov.l @r15+,r6` ... `rts` with
 * `mov.l @r15+,r3` in the delay slot), so the prologue belongs to the same
 * routine: without it the stack would be left 12 bytes off.  The body below
 * therefore describes the whole routine; the object code starts four bytes
 * earlier than the compared ROM range.
 *
 * The routine also takes its arguments in r0 (destination) and r1 (source),
 * not r4/r5, like the SDK string helpers at 0x060564AC / 0x06055D2C; plain C
 * cannot express that.  `mov r0,r3` keeps the destination for the return.
 *
 * Shape:
 *   loop: w = *(u32 *)src; if any byte of w is zero break; *(u32 *)dst = w;
 *         src += 4; dst += 4;          (the ROM pre-loads the next word
 *         before storing the current one and unrolls four words per pass,
 *         but the stored sequence is the same)
 *   then the byte tail from the word containing the NUL (the ROM starts it
 *   at source-8 because two words are pre-loaded), storing each byte
 *   including the terminating NUL, and returns the original destination.
 * `cmp/str r4,r6` with r6 = 0 is "any byte equals 0", tested here with the
 * usual 0x01010101 / 0x80808080 mask. */
#define HASZERO(w) (((w) - 0x01010101u) & ~(w) & 0x80808080u)

u32 FUN_06056740(u32 dst, u32 src)
{
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    u32 w;

    for (;;) {
        w = *(const u32 *)s;
        if (HASZERO(w))
            break;
        *(u32 *)d = w;
        s += 4;
        d += 4;
    }

    while ((*d++ = *s++) != 0)
        ;

    return dst;
}
