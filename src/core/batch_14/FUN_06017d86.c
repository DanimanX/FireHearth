/* ROM 0x06017D86 */
// @func 0x06017D86 DECOMPILED
#include "sh2.h"

/* Encoded-value predicate: the top nibble must be 0xF and the low 7 bits must
 * fall in 24..31.
 *   mov #127,r5 / and r4,r5        -> low = v & 0x7F
 *   shlr16 / shlr8 / mov #15 / and -> high = (v >> 24) & 0xF
 *   cmp/eq #15 ; cmp/ge #24 (bf = below) ; cmp/gt #31 (bt = above)
 * Both bounds compare the extu.b form, so they are unsigned-safe. */
u32 FUN_06017d86(u32 v)
{
    u32 lo = v & 0x7f;

    if (((v >> 24) & 0x0f) == 0x0f && lo >= 24 && lo <= 31)
        return 1;
    return 0;
}
