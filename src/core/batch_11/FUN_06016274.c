/* ROM 0x06016274 */
// @func 0x06016274 DECOMPILED
#include "sh2.h"

/* Byte flag in work RAM; meaning unknown, name kept generic. */
#define G_0609AB02 (*(volatile u8 *)0x0609AB02)

extern void FUN_060165b4(void);

/* If the flag is set, run the handler, clear the flag and report 1.
 * Otherwise report 0. */
s32 FUN_06016274(void)
{
    if (G_0609AB02 == 0) {
        return 0;
    }
    FUN_060165b4();
    G_0609AB02 = 0;
    return 1;
}
