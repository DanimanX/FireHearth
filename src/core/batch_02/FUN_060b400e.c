/* ROM 0x060B400E */
// @func 0x060B400E DECOMPILED
#include "sh2.h"

extern void FUN_060b7da4(void);

/* Plain wrapper around FUN_060b7da4; see FUN_060b3e80 for the redundant
 * pr save/restore the original compiler emits around the `jmp`. */
void FUN_060b400e(void)
{
    FUN_060b7da4();
}
