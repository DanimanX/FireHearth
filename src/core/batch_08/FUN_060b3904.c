/* ROM 0x060B3904 */
// @func 0x060B3904 DECOMPILED
#include "sh2.h"

extern void FUN_060a9b60(void);
extern u32  FUN_060a9c90(void);

/* One-shot setup call, then poll the status routine until it returns 0.
 * r14 holds FUN_060a9c90 for the whole loop. */
void FUN_060b3904(void)
{
    FUN_060a9b60();
    while (FUN_060a9c90() != 0) {
    }
}
