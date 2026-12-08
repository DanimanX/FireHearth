/* ROM 0x0601B1F8 */
// @func 0x0601B1F8 DECOMPILED
#include "sh2.h"

/* Byte cell in High Work RAM; the address is the literal pool slot 0x0601B238.
 * Not qualified `volatile`: the ROM keeps the store in the `rts` delay slot,
 * and GCC only schedules an access there when it is ordinary memory, so the
 * original source was not volatile either. */
#define G_0609AC3B (*(u8 *)0x0609AC3B)

/* Stores the byte in r4 into the global at 0x0609AC3B.
 *   ROM: d3 0f (mov.l .pool(0x0601B238),r3) / 00 0b (rts) /
 *        23 40 (mov.b r4,@r3)
 * r0 is never written, so the function returns void. The semantic role of
 * 0x0609AC3B is not recovered. */
void FUN_0601b1f8(u8 value)
{
    G_0609AC3B = value;
}
