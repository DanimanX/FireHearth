/* ROM 0x06007FFC */
// @func 0x06007FFC DECOMPILED
#include "sh2.h"

extern void FUN_06005410(void);

/* Clears the word at p+0x48, then tail-jumps to FUN_06005410 (no rts of its
 * own; the `jmp @r3` is the return path). */
void FUN_06007ffc(u32 p)
{
    *(volatile u32 *)(p + 0x48) = 0;
    FUN_06005410();
}
