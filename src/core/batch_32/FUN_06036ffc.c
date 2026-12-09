/* ROM 0x06036FFC */
// @func 0x06036FFC DECOMPILED
#include "sh2.h"

extern void FUN_060ac318(void);
extern void FUN_060ac348(u32 arg0, u32 arg1, u32 arg2);
extern void FUN_060ac32c(void);

#define HIGH_WORK_RAM_4B30 (*(u32 *)0x060A4B30)
#define HIGH_WORK_RAM_4BDC (*(u16 *)0x060A4BDC)

void FUN_06036ffc(void)
{
    u16 saved_value;

    FUN_060ac318();
    FUN_060ac348(0, 0x01400000, 0);
    FUN_060ac32c();

    FUN_060ac318();
    FUN_060ac348(0, 0x01400000, 0);
    FUN_060ac32c();

    HIGH_WORK_RAM_4B30 = 1;
    saved_value = HIGH_WORK_RAM_4BDC;
    HIGH_WORK_RAM_4BDC = saved_value;
}
