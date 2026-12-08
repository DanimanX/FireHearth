/* ROM 0x060311C6 */
// @func 0x060311C6 DECOMPILED
#include "sh2.h"

/* 32-bit cell in High Work RAM; the address is the literal pool slot 0x0603121C.
 * Not qualified `volatile`: the ROM keeps the load in the `rts` delay slot,
 * and GCC only schedules an access there when it is ordinary memory, so the
 * original source was not volatile either. */
#define G_060A49BC (*(u32 *)0x060A49BC)

/* Reads the 32-bit cell at 0x060A49BC.
 *   ROM: d3 15 (mov.l .pool(0x0603121C),r3) / 00 0b (rts) /
 *        60 32 (mov.l @r3,r0)
 * The word is returned bit-for-bit in r0. The meaning of 0x060A49BC is not
 * recovered. */
u32 FUN_060311c6(void)
{
    return G_060A49BC;
}
