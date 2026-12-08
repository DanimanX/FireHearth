/* ROM 0x0602C976 */
// @func 0x0602C976 DECOMPILED
#include "sh2.h"

/* Byte cell in High Work RAM; the address is the literal pool slot 0x0602CA94.
 * Not qualified `volatile`: the ROM keeps the load in the `rts` delay slot,
 * and GCC only schedules an access there when it is ordinary memory, so the
 * original source was not volatile either. */
#define G_0609D136 (*(s8 *)0x0609D136)

/* Reads the byte at 0x0609D136.
 *   ROM: d2 47 (mov.l .pool(0x0602CA94),r2) / 00 0b (rts) /
 *        60 20 (mov.b @r2,r0)
 * `mov.b @r2,r0` sign-extends into r0, so the value is s8 widened to the
 * 32-bit return register. The meaning of 0x0609D136 is not recovered. */
s32 FUN_0602c976(void)
{
    return G_0609D136;
}
