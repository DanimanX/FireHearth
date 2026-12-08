/* ROM 0x06027DD8 */
// @func 0x06027DD8 DECOMPILED
#include "sh2.h"

/* 16-bit cell in High Work RAM; the address is the literal pool slot 0x06027E60.
 * Not qualified `volatile`: the ROM keeps the load in the `rts` delay slot,
 * and GCC only schedules an access there when it is ordinary memory, so the
 * original source was not volatile either. */
#define G_060A173C (*(s16 *)0x060A173C)

/* Reads the 16-bit cell at 0x060A173C.
 *   ROM: d3 21 (mov.l .pool(0x06027E60),r3) / 00 0b (rts) /
 *        60 31 (mov.w @r3,r0)
 * `mov.w @r3,r0` sign-extends into r0, so the value is s16 widened to the
 * 32-bit return register. The meaning of 0x060A173C is not recovered. */
s32 FUN_06027dd8(void)
{
    return G_060A173C;
}
