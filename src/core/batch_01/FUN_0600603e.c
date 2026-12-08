/* ROM 0x0600603E */
// @func 0x0600603E DECOMPILED
#include "sh2.h"

/* Sets the same flag byte as FUN_06006036 to 1. The value is materialised in
 * r1, then stored in the delay slot of `rts` (r0 is loaded with the address on
 * the way, but that is not a return value). */
#define G_06083F69 (*(volatile u8 *)0x06083F69)

void FUN_0600603e(void)
{
    G_06083F69 = 1;
}
