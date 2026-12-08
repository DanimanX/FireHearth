/* ROM 0x06030A72 */
// @func 0x06030A72 DECOMPILED
#include "sh2.h"

extern void FUN_06030d8a(u32 a, u32 b, u32 c);

/* Pure forwarder: r4/r5/r6 are loaded with 0x10, 0x0C and 0x1B (r4 in the
 * `bra` delay slot) and the branch goes straight to FUN_06030d8a's entry. */
void FUN_06030a72(void)
{
    FUN_06030d8a(0x10, 0xC, 0x1B);
}
