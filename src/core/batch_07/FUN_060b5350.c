/* ROM 0x060B5350 */
// @func 0x060B5350 DECOMPILED
#include "sh2.h"

/* Installs four code pointers at +4..+16 of the structure whose base is the
 * word stored at 0x060C46C8 (the same object table FUN_060b52c0 copies
 * from). The four values are entry points the symbol table does not list:
 * 0x060BB5CA is exactly one past the end of FUN_060bb554 (0x060BB554+0x76)
 * and 0x060BB6FC, 0x060BB7D6, 0x060BB7E2 lie past the end of FUN_060bb784
 * (0x060BB784+0x52 = 0x060BB7D6), so they are sub-entry points inside those
 * routines. They are kept as literals rather than invented function names.
 * The last store is the `rts` delay slot. */
#define G_060C46C8 (*(volatile u32 *)0x060C46C8)

void FUN_060b5350(void)
{
    volatile u32 *table = (volatile u32 *)(G_060C46C8 + 4);

    table[0] = 0x060BB5CA;
    table[1] = 0x060BB6FC;
    table[2] = 0x060BB7E2;
    table[3] = 0x060BB7D6;
}
