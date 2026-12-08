/* ROM 0x0600613C */
// @func 0x0600613C DECOMPILED
#include "sh2.h"

/* Trampoline: r2 = &G_06083F30, r0 = *r2, `jmp @r0` (arguments in r4-r7 pass
 * through untouched). Same shape as FUN_0600612c, next slot of the table. */
#define G_06083F30 (*(volatile u32 *)0x06083F30)

void FUN_0600613c(void)
{
    ((void (*)(void))G_06083F30)();
}
