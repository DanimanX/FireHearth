/* ROM 0x0603F76E */
// @func 0x0603F76E DECOMPILED
#include "sh2.h"

/* 16-bit High Work RAM field, returned zero-extended (`extu.w` in the `rts`
 * delay slot is what forces the unsigned width). */
#define G_060A6962 (*(u16 *)0x060A6962)

u16 FUN_0603f76e(void)
{
    return G_060A6962;
}
