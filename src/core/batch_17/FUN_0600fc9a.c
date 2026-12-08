/* ROM 0x0600FC9A */
// @func 0x0600FC9A DECOMPILED
#include "sh2.h"

extern u32 FUN_06007ba2(u32);

/* FUN_06007ba2 returns 0x0608F0A8 + 2 * index, so with r4 = (u8)arg << 4 it
 * yields the record base for entry (arg & 0xFF) of a 16-byte-record table.
 *
 * The loop then copies 16 words from that record to 0x0609ABDE. Per pass it
 * stores two words and advances the destination twice, then once more in the
 * `bf/s` delay slot, i.e. four bytes per pass; the counter in r4 grows by 2
 * and the loop ends when its sign-extended byte reaches 16 (8 passes). */
void FUN_0600fc9a(u32 a)
{
    vu16 *src = (vu16 *)FUN_06007ba2((u8)a << 4);
    vu16 *dst = (vu16 *)0x0609ABDE;
    s32 n;

    n = 0;
    do {
        dst[0] = src[0];
        src++;
        dst[1] = src[0];
        src++;
        n += 2;
        dst += 2;
    } while ((s8)n < 16);
}
