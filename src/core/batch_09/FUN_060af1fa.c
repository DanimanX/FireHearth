/* ROM 0x060AF1FA */
// @func 0x060AF1FA DECOMPILED
#include "sh2.h"

typedef struct {
    u8 pad[12];
    volatile u16 f0c;
} Obj_060af1fa;

/* Status byte in High Work RAM; only bit 7 is known to be a flag. */
#define G_060C3568    (*(volatile u8 *)0x060C3568)
#define G_060C3528    ((Obj_060af1fa *)0x060C3528)

/* Forces bit 7 of the status byte on, then clears bit 15 of the u16 field and
 * returns the masked word, exactly as the original read-modify-writes it.
 * Field semantics are unknown; the offsets are the only fact here. */
u32 FUN_060af1fa(void)
{
    u32 v;

    G_060C3568 = (u8)((G_060C3568 & 0x7F) | 0x80);
    v = G_060C3528->f0c & 0x7FFF;
    G_060C3528->f0c = (u16)v;
    return v;
}
