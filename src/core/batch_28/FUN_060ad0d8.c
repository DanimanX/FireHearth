/* ROM 0x060AD0D8 */
// @func 0x060AD0D8 DECOMPILED
#include "sh2.h"

/* Writes one packed command into the word at 0x060C3528.
 *
 * Each halfword update is bracketed by a read-modify-write of the byte at
 * 0x060C3568 (low 7 bits kept, bit 7 forced on), which the listing repeats
 * verbatim twice - a write-enable/strobe handshake around each halfword.
 * First the low 12 bits of the word (mask from the word literal at
 * 0x060AD114, value 0x0FFF) take (second argument & 0xFF) << 12 (zext byte,
 * shll8, shll2, shll2); then the bits 8..11 field (mask 0x0000F0FF from the
 * pool at 0x060AD120) takes the first argument shifted left by 8.  The
 * second store sits in the `rts` delay slot. */
#define G_060C3568 (*(volatile u8 *)0x060C3568)
#define G_060C3528 (*(volatile u16 *)0x060C3528)

void FUN_060ad0d8(u32 field, u8 value)
{
    u32 v = (u32)value << 12;
    u32 f = field << 8;

    G_060C3568 = (u8)((G_060C3568 & 127) | 128);
    G_060C3528 = (u16)((G_060C3528 & 0x0FFF) | v);
    G_060C3568 = (u8)((G_060C3568 & 127) | 128);
    G_060C3528 = (u16)((G_060C3528 & 0xF0FF) | f);
}
