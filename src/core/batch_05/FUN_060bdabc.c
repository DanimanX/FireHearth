/* ROM 0x060BDABC */
// @func 0x060BDABC DECOMPILED
#include "sh2.h"

/* Splits one 32-bit word read from 0xFFFFFFB0 (SH-2 on-chip register window,
 * register not identified) into two status bits and stores them as dwords:
 *   out[0] = value & 4
 *   out[1] = value & 2
 * The word is loaded once and masked twice; the last store is in the rts delay
 * slot. */
#define G_FFFFFFB0 (*(volatile u32 *)0xFFFFFFB0)

void FUN_060bdabc(u32 *out)
{
    u32 v = G_FFFFFFB0;

    out[0] = v & 4u;
    out[1] = v & 2u;
}
