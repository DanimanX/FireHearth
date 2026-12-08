/* ROM 0x060B54B6 */
// @func 0x060B54B6 DECOMPILED
#include "sh2.h"

/* Clears the 32-bit word pointed to by r4. The zero is materialised in r3 and
 * the store happens in the delay slot of `rts`, so it always executes. r4 is
 * only ever written through, so it is a pointer argument. */
void FUN_060b54b6(u32 *p)
{
    *p = 0;
}
