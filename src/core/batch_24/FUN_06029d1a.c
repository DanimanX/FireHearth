/* ROM 0x06029D1A */
// @func 0x06029D1A DECOMPILED
#include "sh2.h"

/* Scatters `count` halfwords into the table at 0x0608F0A8.
 *
 * Arguments: r4 = index (destination = 0x0608F0A8 + 2 * r4), r5 = count,
 * r6 = source pointer.  The prologue jumps straight to the loop test with
 * `add r3,r6` in the `bra` delay slot, and the body is entered only when the
 * count is non-zero (`tst r5,r5; bf/s`, with `add #-1,r5` in the delay slot).
 *
 * Per element (pool literal 0x06029D6C = 0x0608F0A8, 0x06029D70 = 0x00008000):
 *   if (dst & 0x8000) { if (*src != 0) store; }
 *   else if (index >= 0x0200) store;            (word 0x06029DA0 = 0x0200)
 *   store is `*dst = *src`; dst += 2, src += 2.
 * Finally the word at 0x0608F0A6 is set to 1.
 *
 * Note on the recorded size: symbols.txt gives 0x3C bytes, which covers only
 * the prologue up to the inline table at 0x06029D2A.  The loop body lives at
 * 0x06029D74 and the epilogue at 0x06029D96 (ending 0x06029D9E); both use the
 * pool slots loaded by the prologue and r14, pushed here and popped there.
 * The whole body is transcribed. */
void FUN_06029d1a(u32 index, s32 count, const u16 *src)
{
    u16 *dst = (u16 *)(0x0608F0A8 + index * 2);

    while (count != 0) {
        if ((*dst & 0x8000) != 0) {
            if (*src != 0)
                *dst = *src;
        } else if (index >= 0x0200) {
            *dst = *src;
        }
        dst++;
        src++;
        count--;
    }

    *(u16 *)0x0608F0A6 = 1;
}
