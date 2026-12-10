/* ROM 0x060B7A24 */
// @func 0x060B7A24 DECOMPILED
#include "sh2.h"

/* Snapshots four 16-bit status words of the 0x25890000 window into d[0..3].
 * The addresses are the cache-through alias of 0x05890000, which is outside
 * the documented Saturn map (see FUN_060b780e.c), so they stay raw addresses
 * and their meaning is unconfirmed. The fourth word is read as @(4,r3) off
 * the 0x25890020 base and stored in the `rts` delay slot. */
typedef struct {
    volatile u16 cr3;
    u16 pad;
    volatile u16 cr4;
} RegPair_060b7a24;

void FUN_060b7a24(u16 *d)
{
    d[0] = *(volatile u16 *)0x25890018;
    d[1] = *(volatile u16 *)0x2589001C;
    d[2] = ((RegPair_060b7a24 *)0x25890020)->cr3;
    d[3] = ((RegPair_060b7a24 *)0x25890020)->cr4;
}
