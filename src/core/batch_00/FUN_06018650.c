/* ROM 0x06018650 */
// @func 0x06018650 DECOMPILED
#include "sh2.h"

/* Byte cell in High Work RAM; the address is the literal pool slot 0x060186D8.
 * Not qualified `volatile`: the ROM keeps the store in the `rts` delay slot,
 * and GCC only schedules an access there when it is ordinary memory, so the
 * original source was not volatile either. */
#define G_0609AB08 (*(u8 *)0x0609AB08)

/* Stores the byte in r4 into the global at 0x0609AB08.
 *   ROM: d2 21 (mov.l .pool(0x060186D8),r2) / 00 0b (rts) /
 *        22 40 (mov.b r4,@r2)
 * r0 is never written, so the function returns void. The semantic role of
 * 0x0609AB08 is not recovered. */
void FUN_06018650(u8 value)
{
    G_0609AB08 = value;
}
