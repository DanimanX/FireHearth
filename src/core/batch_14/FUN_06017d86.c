/* ROM 0x06017D86 */
// @func 0x06017D86 MATCHING
#include "sh2.h"

/* Encoded-value predicate: the top nibble must be 0xF and the low 7 bits must
 * fall in 24..31. */
u32 FUN_06017d86(u32 v)
{
    u8 lo = (u8)(v & 0x7f);
    u8 hi = (u8)((v >> 24) & 0x0f);

    return (hi == 0x0f && lo >= 24 && lo <= 31) ? 1 : 0;
}
