/* Translation unit tu_060b21e0 (0x060B21E0..0x060B2200, 32 bytes)
 *
 * Linear congruential PRNG (seed setter + next-value generator: x = 5*x + 0x3573)
 * sharing a single literal pool at 0x060B21FA..0x060B2200.
 *
 * Verified byte-identical under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 * all 32 bytes (both functions + shared literal pool) match retail verbatim.
 */
#include "sh2.h"

#define G_PRNG_SEED (*(u32 *)0x060C5548)

/* ROM 0x060B21E0 */
// @func 0x060B21E0 MATCHING
void mkr_rand_seed(u32 value)
{
    G_PRNG_SEED = value;
}

/* ROM 0x060B21E6 */
// @func 0x060B21E6 MATCHING
u32 mkr_rand_next(void)
{
    G_PRNG_SEED = G_PRNG_SEED * 5 + 0x3573;
    return G_PRNG_SEED;
}
