/* ROM 0x0603049C */
// @func 0x0603049C DECOMPILED
#include "sh2.h"

/* Returns the constant 0x060BFBB4 (a High Work RAM address) in r0.
 *   ROM: d0 0a (mov.l .pool(0x060304C8),r0) / 00 0b (rts) / 00 09 (nop)
 * No memory is touched here - the literal pool slot itself holds the value,
 * so the routine is a plain constant getter. What the cell at 0x060BFBB4
 * holds is not recovered; the address is returned as a u32. */
u32 FUN_0603049c(void)
{
    return 0x060BFBB4;
}
