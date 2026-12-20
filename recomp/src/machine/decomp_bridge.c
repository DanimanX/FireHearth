/* FireHearth recomp: gradual substitution bridge for portable decompiled C functions from ../src.
 *
 * Each entry in fh_decomp_overrides[] replaces the statically recompiled basic block at its
 * Saturn address with hand-ported C derived from the verified MATCHING decompilation in ../src.
 * Under `fhrun --verify`, these overrides are checked against the SH-2 interpreter just like
 * recompiled blocks, guaranteeing 0 behavioral or cycle divergences. */
#include "native.h"
#include "sh2_ops.h"

/* src/core/tu/tu_06005308.c: FUN_06005410 (0x06005410, 6B, MATCHING)
 *   void FUN_06005410(u32 *p) { *p = 0; }
 * SH-2 retail sequence: mov #0,r3; rts; mov.l r3,@r4 */
static void decomp_06005410(sh2_t *c)
{
    c->r[3] = 0;
    c->bus.wr32(c->bus.ctx, c->r[4], 0);
    c->pc = c->pr;
    c->cycles += 3;
    sh2_native_ran = 2;
}

const fh_native_block_t fh_decomp_overrides[] = {
    { 0x06005410u, 6, 2, decomp_06005410 },
};

const int fh_decomp_override_count = (int)(sizeof fh_decomp_overrides / sizeof fh_decomp_overrides[0]);
