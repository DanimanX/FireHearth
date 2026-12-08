/* ROM 0x060B79F6 */
// @func 0x060b79f6 DECOMPILED
#include "sh2.h"

/* Destination is a literal pool entry (0x25890018). It falls outside every
 * documented Saturn region (VDP1 is at 0x05C00000, work RAM at 0x06000000),
 * so the address is kept exactly as the ROM has it and the mapping is
 * unknown. Each store advances by 4 bytes but writes a halfword. */
#define G_25890018 ((volatile u16 *)0x25890018)

void FUN_060b79f6(u16 *src)
{
    volatile u16 *dst = G_25890018;

    dst[0] = src[0];
    dst[2] = src[1];
    dst[4] = src[2];
    dst[6] = src[3];
}
