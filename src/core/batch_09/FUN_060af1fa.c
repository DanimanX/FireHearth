/* ROM 0x060AF1FA */
// @func 0x060AF1FA DECOMPILED
#include "sh2.h"

/* Status byte in High Work RAM; only bit 7 is known to be a flag. */
#define G_060C3568    (*(volatile u8 *)0x060C3568)
/* Word field at +0x0C of the structure based at 0x060C3528. */
#define W_060C3528_0C (*(volatile u16 *)(0x060C3528 + 0x0C))

/* Forces bit 7 of the status byte on, then clears bit 15 of the u16 field and
 * returns the masked word, exactly as the original read-modify-writes it.
 * Field semantics are unknown; the offsets are the only fact here. */
u32 FUN_060af1fa(void)
{
    u16 v;

    G_060C3568 = (G_060C3568 & 0x7F) | 0x80;
    v = W_060C3528_0C & 0x7FFF;
    W_060C3528_0C = v;
    return v;
}
