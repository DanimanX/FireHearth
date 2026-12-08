/* ROM 0x06006A50 */
// @func 0x06006A50 DECOMPILED
#include "sh2.h"

#define G_0608F090 (*(volatile u8 *)0x0608F090) /* busy/armed flag */

extern void FUN_060b47c2(u32);

/* If the flag at 0x0608F090 is set, clear it and hand 0x06085178 to
 * FUN_060b47c2 (worker/close routine; the flag write lands before the call). */
void FUN_06006a50(void)
{
    if (G_0608F090 != 0) {
        G_0608F090 = 0;
        FUN_060b47c2(0x06085178);
    }
}
