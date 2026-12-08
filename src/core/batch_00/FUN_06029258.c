/* ROM 0x06029258 */
// @func 0x06029258 DECOMPILED
#include "sh2.h"

/* Byte cell in High Work RAM; the address is the literal pool slot 0x060292AC.
 * Not qualified `volatile`: the ROM keeps the load in the `rts` delay slot,
 * and GCC only schedules an access there when it is ordinary memory, so the
 * original source was not volatile either. */
#define G_060A47D8 (*(s8 *)0x060A47D8)

/* Reads the byte at 0x060A47D8.
 *   ROM: d3 14 (mov.l .pool(0x060292AC),r3) / 00 0b (rts) /
 *        60 30 (mov.b @r3,r0)
 * `mov.b @r3,r0` sign-extends into r0, so the value is s8 widened to the
 * 32-bit return register. The meaning of 0x060A47D8 is not recovered. */
s32 FUN_06029258(void)
{
    return G_060A47D8;
}
