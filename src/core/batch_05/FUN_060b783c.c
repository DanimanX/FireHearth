/* ROM 0x060B783C */
// @func 0x060B783C DECOMPILED
#include "sh2.h"

/* Publishes the constant 0x0BE1 (3041) through FUN_060b7828, which stores it
 * as a halfword to 0x25890008, then clears the halfword at 0x060C4744 (High
 * Work RAM).  The zero store is in the rts delay slot, so it always runs. */
extern void FUN_060b7828(u16 value);

#define G_060C4744 (*(volatile u16 *)0x060C4744)

void FUN_060b783c(void)
{
    FUN_060b7828(0x0BE1);   /* 3041 */
    G_060C4744 = 0;
}
