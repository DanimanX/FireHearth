/* ROM 0x0601E06C */
// @func 0x0601E06C DECOMPILED
#include "sh2.h"

extern void FUN_0602c4fc(void);

/* Tail call through a literal pool slot (the target 0x0602C4FC is ~58 KiB
 * away, outside the +/-4 KiB reach of `bra`, so the original uses the
 * register-indirect form).
 *   ROM: d3 65 (mov.l .pool(0x0601E204),r3) / 43 2b (jmp @r3) / 00 09 (nop)
 * r4-r7 are passed through untouched; the callee's own signature was not
 * recovered, so it is declared void/void here. */
void thunk_thunk_FUN_0602c4fc(void)
{
    FUN_0602c4fc();
}
