/* ROM 0x0603F092 */
// @func 0x0603F092 DECOMPILED
#include "sh2.h"

extern void FUN_0600612c(void);
extern s32  FUN_0600613c(void);
extern void FUN_060aeb48(void);

/* Start something, then pump FUN_060aeb48 until FUN_0600613c reports 1.
 * (0x0600612c / 0x0600613c are 8-byte stubs, probably a start poll/stop
 * pair around the 0x060AEB48 task step.) */
void FUN_0603f092(void)
{
    FUN_0600612c();
    while (FUN_0600613c() != 1)
        FUN_060aeb48();
}
