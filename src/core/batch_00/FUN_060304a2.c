/* ROM 0x060304A2 */
// @func 0x060304A2 DECOMPILED
#include "sh2.h"

/* Returns the constant 0x060C0C70 (a High Work RAM address) in r0.
 *   ROM: d0 0a (mov.l .pool(0x060304CC),r0) / 00 0b (rts) / 00 09 (nop)
 * No memory is touched here - the literal pool slot itself holds the value,
 * so the routine is a plain constant getter. What the cell at 0x060C0C70
 * holds is not recovered; the address is returned as a u32. */
u32 FUN_060304a2(void)
{
    return 0x060C0C70;
}
