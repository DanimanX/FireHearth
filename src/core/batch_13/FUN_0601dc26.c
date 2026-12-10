/* ROM 0x0601DC26 */
// @func 0x0601DC26 DECOMPILED
#include "sh2.h"

extern void FUN_06006134(void);
extern s32  FUN_06006144(void);
extern void FUN_06005b24(void);
extern void vdp2_disable_display(void);

/* Start, pump FUN_06005b24 until FUN_06006144 reports 1, then tail-jump to
 * vdp2_disable_display. */
void FUN_0601dc26(void)
{
    FUN_06006134();
    while (FUN_06006144() != 1)
        FUN_06005b24();
    vdp2_disable_display();
}
