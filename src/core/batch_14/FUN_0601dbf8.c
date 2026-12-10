/* ROM 0x0601DBF8 */
// @func 0x0601DBF8 DECOMPILED
#include "sh2.h"

extern void vdp2_enable_display(void);
extern void FUN_0600612c(void);
extern u32 FUN_0600613c(void);
extern void FUN_06005b24(void);

/* Frame pump: two one-shot setups, then
 *   bra -> the `jsr FUN_0600613c` test first (the loop body is only reached
 *   through the `bf` at 0x0601DC1C), i.e. pump FUN_06005b24 until
 *   FUN_0600613c() reports 1. */
void FUN_0601dbf8(void)
{
    vdp2_enable_display();
    FUN_0600612c();
    while (FUN_0600613c() != 1)
        FUN_06005b24();
}
