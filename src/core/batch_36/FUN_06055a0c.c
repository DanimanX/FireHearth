/* ROM 0x06055A0C */
// @func 0x06055A0C DECOMPILED
#include "sh2.h"

/* SH-2 runtime unsigned 32-bit division helper (original ABI: divisor in r0,
 * dividend in r1, quotient returned in r0). On division by zero, stores error
 * code 0x0000044E at 0x060A7164 and returns 0. */
#define G_060A7164 (*(volatile u32 *)0x060A7164)

u32 FUN_06055a0c(u32 divisor, u32 dividend)
{
    if (divisor == 0) {
        G_060A7164 = 0x0000044EU;
        return 0;
    }
    return dividend / divisor;
}
