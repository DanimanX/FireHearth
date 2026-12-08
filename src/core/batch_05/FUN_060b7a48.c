/* ROM 0x060B7A48 */
// @func 0x060B7A48 NON_MATCHING
#include "sh2.h"

/* Block copy through FUN_06055c34, which is not a normal C function: it is a
 * jump-table driven copy helper whose byte count arrives in r0, its
 * destination in r1 and its source in r2 (see
 * work/decomp/06055c34_FUN_06055c34.c: `switch (in_r0)` over the count, then
 * `*in_r1 = *in_r2` pairs).  The listing sets r1 = arg0, r2 = 0x060C58CC and
 * r0 = 8 in the jsr delay slot, i.e. this routine copies the 8-byte constant
 * block at 0x060C58CC into arg0.
 * C places arguments in r4-r7 only, and no r0/r1/r2 calling convention can be
 * expressed from C, so the call below does NOT reproduce the original
 * register setup (the count would be handed over in r4).  The semantics - an
 * 8-byte copy from 0x060C58CC into arg0 - are stated, but the code is not
 * equivalent to the ROM, hence NON_MATCHING rather than DECOMPILED. */
extern void FUN_06055c34(u32 count, void *dst, const void *src);

void FUN_060b7a48(void *dst)
{
    FUN_06055c34(8, dst, (const void *)0x060C58CC);
}
