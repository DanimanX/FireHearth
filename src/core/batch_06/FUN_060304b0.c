/* ROM 0x060304B0 */
// @func 0x060304B0 DECOMPILED
#include "sh2.h"

/* Zero-fill BSS: u32 stores from 0x060BFBB4 up to (excluding) 0x060C0C70.
 * The start >= end case falls straight through because of the `bt/s`. */
#define BSS_060BFBB4 0x060BFBB4u
#define BSS_END_060C0C70 0x060C0C70u

void FUN_060304b0(void)
{
    volatile u32 *p;

    for (p = (volatile u32 *)BSS_060BFBB4;
         p < (volatile u32 *)BSS_END_060C0C70;
         p++)
        *p = 0;
}
