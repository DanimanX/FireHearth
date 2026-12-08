/* ROM 0x0603F050 */
// @func 0x0603F050 DECOMPILED
#include "sh2.h"

/* Runs three setup stages, then polls the input halfword at 0x060A13D2 until
 * either bit 7 (0x80, the mask loaded from the word literal at 0x0603F128)
 * or bit 4 (0x10) is set.  The poll body calls FUN_060aeb48 then FUN_060043da
 * and re-reads the halfword once per pass; the first pass always executes
 * (the loop test is a do/while), and the read is zero-extended by extu.w. */
extern void FUN_0603f1f6(void);
extern void FUN_0603f2d4(void);
extern void FUN_0603f092(void);
extern void FUN_060aeb48(void);
extern void FUN_060043da(void);

#define G_060A13D2 (*(const volatile u16 *)0x060A13D2)

void FUN_0603f050(void)
{
    u16 v;

    FUN_0603f1f6();
    FUN_0603f2d4();
    FUN_0603f092();

    do {
        FUN_060aeb48();
        FUN_060043da();
        v = G_060A13D2;
        if ((v & 0x0080) != 0)
            break;
    } while ((v & 0x0010) == 0);
}
