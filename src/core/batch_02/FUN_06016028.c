/* ROM 0x06016028 */
// @func 0x06016028 DECOMPILED
#include "sh2.h"

/* Byte cell cleared here; non-volatile so the write can occupy the `rts`
 * delay slot (see FUN_0600b3d4). */
#define G_0609AB00 (*(u8 *)0x0609AB00)

void FUN_06016028(void)
{
    G_0609AB00 = 0;
}
