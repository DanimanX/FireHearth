/* ROM 0x0600612C */
// @func 0x0600612C DECOMPILED
#include "sh2.h"

/* Trampoline: r1 = &G_06083F28, r2 = *r1, `jmp @r2`. Loads a function pointer
 * out of a table in High Work RAM and jumps to it with r4-r7 untouched, so the
 * callee sees whatever arguments the caller passed. The slot's meaning (which
 * callback gets installed there) is set elsewhere in the image, hence the
 * G_ name and the plain `void (void)` prototype. */
#define G_06083F28 (*(volatile u32 *)0x06083F28)

void FUN_0600612c(void)
{
    ((void (*)(void))G_06083F28)();
}
