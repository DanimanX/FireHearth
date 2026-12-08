/* ROM 0x06007BAC */
// @func 0x06007BAC DECOMPILED
#include "sh2.h"

/* Stores the halfword 1 at 0x0608F0A6 (High Work RAM) in the delay slot of
 * `rts`. Paired with FUN_06007bb4, which exchanges the neighbouring halfword
 * at 0x0608F0A4. Meaning of the pair is unconfirmed. */
#define G_0608F0A6 (*(volatile u16 *)0x0608F0A6)

void FUN_06007bac(void)
{
    G_0608F0A6 = 1;
}
