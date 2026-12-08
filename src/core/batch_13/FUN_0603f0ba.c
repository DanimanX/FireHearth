/* ROM 0x0603F0BA */
// @func 0x0603F0BA DECOMPILED
#include "sh2.h"

extern void FUN_06006134(void);
extern s32  FUN_06006144(void);
extern void FUN_060aeb48(void);

/* Same shape as FUN_0603f092 with the other poll pair (0x06006134 /
 * 0x06006144) and the same task step FUN_060aeb48. */
void FUN_0603f0ba(void)
{
    FUN_06006134();
    while (FUN_06006144() != 1)
        FUN_060aeb48();
}
