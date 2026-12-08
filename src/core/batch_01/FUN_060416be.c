/* ROM 0x060416BE */
// @func 0x060416BE DECOMPILED
#include "sh2.h"

/* Byte getter for one cell of High Work RAM. `mov.b @r3,r0` executes in the
 * delay slot of `rts`, so the load always happens, and MOV.B @Rm,Rn sign
 * extends: the caller receives an s32 built from a signed 8-bit value.
 * What G_060A6CD0 means is unknown (nothing in this function initialises it). */
#define G_060A6CD0 (*(volatile s8 *)0x060A6CD0)

s32 FUN_060416be(void)
{
    return G_060A6CD0;
}
