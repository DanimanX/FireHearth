/* ROM 0x060BD810 */
// @func 0x060BD810 DECOMPILED
#include "sh2.h"

extern u16 FUN_060b780e(void);

/* Tests whether any of the bits in `mask` is set in the status word that
 * FUN_060b780e reads (it returns *(volatile u16 *)0x25890008 and ignores
 * its argument registers).
 *   mov.w r4,@r15 (spill mask) ; jsr ; mov.w @r15,r0 ; extu.w both ; and
 *   tst r0,r0 ; bt -> mov #0,r0 ; else mov #1,r0
 * The mask is spilled to the stack before the call and read back after it
 * (mov.w r4,@r15 / mov.w @r15,r0); the volatile local keeps that spill.
 * FUN_060b780e takes no arguments - r4 happens to hold `mask` at the call
 * and is ignored by the callee. */
u32 FUN_060bd810(u16 arg)
{
    volatile u16 mask = arg;

    if ((mask & FUN_060b780e()) != 0)
        return 1;
    return 0;
}
