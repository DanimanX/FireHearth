/* ROM 0x060B3E6C */
// @func 0x060B3E6C DECOMPILED
#include "sh2.h"

#define G_060C46C4 (*(volatile u32 *)0x060C46C4)

extern void FUN_060b7ce4(void);

u32 FUN_060b3e6c(void)
{
    G_060C46C4 = 0;
    FUN_060b7ce4();
    return 1;              /* `mov #1,r0` in the epilogue */
}
