/* ROM 0x0605614E */
// @func 0x0605614E NON_MATCHING
#include "sh2.h"

/* Not coherent code: this is a switch-dispatch fragment of the routine at
 * 0x06056158. It only sets r10 = 0, r8 = 0x000007FF (BIOS-region constant
 * from the pool) and r1 = 0, then `bra 0x06056264` enters the middle of
 * FUN_06056158 rather than a function entry; it has no rts of its own and
 * the r0 = 8 it loads is consumed by that outer body. Left as a stub. */
