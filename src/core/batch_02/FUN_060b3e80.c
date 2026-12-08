/* ROM 0x060B3E80 */
// @func 0x060B3E80 DECOMPILED
#include "sh2.h"

extern void FUN_060b7d22(void);

/* Plain wrapper: the body is only the tail call. The original also saves pr
 * around the `jmp` (`sts.l pr,@-r15` / `lds.l @r15+,pr`), a redundant pair the
 * 1995 compiler always emitted for a tail call; GCC -O2 drops it. */
void FUN_060b3e80(void)
{
    FUN_060b7d22();
}
