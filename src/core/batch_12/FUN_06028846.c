/* ROM 0x06028846 */
// @func 0x06028846 DECOMPILED
#include "sh2.h"

extern void FUN_060292e0(u32 mode);
extern void FUN_06006938(u32 handle);

/* Shutdown step: when the state word at 0x0609CCD0 is 1 the module is told
 * to stop (FUN_060292e0(2)); if a handle is still registered at
 * 0x060A1744 (0xFFFFFFFF means "none") it is closed through FUN_06006938
 * with the argument taken from 0x060A1748, and the handle is invalidated. */
void FUN_06028846(void)
{
    if (*(volatile u16 *)0x0609CCD0 == 1)
        FUN_060292e0(2);

    if (*(volatile u32 *)0x060A1744 != 0xFFFFFFFF)
        FUN_06006938(*(volatile u32 *)0x060A1748);

    *(volatile u32 *)0x060A1744 = 0xFFFFFFFF;
}
