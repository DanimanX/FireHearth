/* ROM 0x0601DFB4 */
// @func 0x0601DFB4 DECOMPILED
#include "sh2.h"

/* FUN_0601dfe2 stores (0x00008000 + a0, 0x00008000 + a1, a2, a3) into the
 * work-RAM block at 0x060A4840, so this wrapper biases both coordinate
 * arguments by fixed pool constants and forwards r6/r7 untouched. */
extern void FUN_0601dfe2(u32 a0, u32 a1, u32 a2, u32 a3);

void FUN_0601dfb4(u32 a0, u32 a1, u32 a2, u32 a3)
{
    FUN_0601dfe2(a0 + 0x00A00000, a1 + 0x00780000, a2, a3);
}
