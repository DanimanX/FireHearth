/* ROM 0x060BF410 */
// @func 0x060BF410 DECOMPILED
#include "sh2.h"

/* Byte copy out of sound RAM into the byte array at 0x060C54C4:
 *   dst[a0] = src[*(u32 *)0x25A00404 + a0 * 2]
 * 0x25A000A0 is the cache-through alias of 0x05A000A0 (SCSP sound RAM), so
 * the source offset is a 32-bit base word read from 0x25A00404 plus a
 * halfword-scaled index; `a0` is therefore a table index, not a byte offset.
 * The destination address is also the store target of the `rts` delay slot.
 * The meaning of the array at 0x060C54C4 is unknown, so it keeps a G_ name. */
#define G_060C54C4 ((volatile u8 *)0x060C54C4)
#define G_25A00404 (*(volatile u32 *)0x25A00404)
#define G_25A000A0 ((volatile u8 *)0x25A000A0)

void FUN_060bf410(u32 a0)
{
    G_060C54C4[a0] = G_25A000A0[G_25A00404 + a0 * 2];
}
