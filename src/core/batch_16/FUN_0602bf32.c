/* ROM 0x0602BF32 */
// @func 0x0602BF32 DECOMPILED
#include "sh2.h"

extern void FUN_06006b20(u32);
extern u32 FUN_06006b28(u32 *, u32);

/* Two halves joined by `bra 0x0602BF40` (with the `lds.l @r15+,pr` pop in the
 * delay slot), so the second prologue at 0x0602BF40 runs right after the
 * first part returns - one routine in the symbol table.
 *   pool[0x0602C0B8] = 0x060BFBD6  argument of FUN_06006b20
 *   pool[0x0602C0BC] = 0x06006B20
 *   pool[0x0602C0C0] = 0x0609D154  dword cell read back and updated
 *   pool[0x0602C0C4] = 0x060A7E00  second argument of FUN_06006b28
 *   pool[0x0602C0C8] = 0x06006B28
 * FUN_06006b28 receives r4 = &frame[0] and r5 = 0x060A7E00 and leaves an
 * address there; the code then reads the byte at +7 of that address, subtracts
 * '0' and folds it into the cell: cell = cell - (byte - '0') + 1.  r0 = the
 * new cell value on the `rts`. */
#define G_0609D154 (*(u32 *)0x0609D154)

s32 FUN_0602bf32(void)
{
    u32 ptr;
    u32 n;

    FUN_06006b20(0x060BFBD6);

    G_0609D154 = FUN_06006b28(&ptr, 0x060A7E00);

    n = (u32)sh2_rd8(ptr + 7) - 48;
    G_0609D154 = G_0609D154 - n + 1;

    return (s32)G_0609D154;
}
