/* ROM 0x060419EC */
// @func 0x060419EC DECOMPILED
#include "sh2.h"

extern void FUN_06041a3c(s32 i);
extern void FUN_0604154e(void);

#define G_060A48F9 (*(volatile u8 *)0x060A48F9)

/* Raises a flag, initialises slots 0..7 through FUN_06041a3c (two per loop
 * iteration, the counter being bumped in each call's delay slot) and then
 * tail-jumps to FUN_0604154e. */
void FUN_060419ec(void)
{
    s32 i = 0;

    G_060A48F9 = 1;
    do {
        FUN_06041a3c(i++);
        FUN_06041a3c(i++);
    } while (i < 8);
    FUN_0604154e();
}
