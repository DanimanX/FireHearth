/* Translation unit tu_060ba2dc (0x060BA2DC..0x060BA324, 72 bytes)
 *
 * 12-byte and 24-byte record indexing helpers plus tail-call forwarder to
 * FUN_060ba324.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060ba2dc (18B): DECOMPILED (78%; identical 9 insns and registers,
 *     retail SHC interleaves the r0/r3 shift chains).
 *   - FUN_060ba2ee (20B): DECOMPILED (90%; identical 10 insns and registers,
 *     retail SHC interleaves the r0/r3 shift chains).
 *   - FUN_060ba302 (22B): DECOMPILED (82%; identical 11 insns and registers,
 *     retail SHC interleaves the r0/r3 shift chains).
 *   - FUN_060ba318 (6B):  DECOMPILED (50%; tail call to FUN_060ba324(0x00FFFFFF);
 *     retail uses linker-relaxed `bra` vs SHC's `mov.l; jmp @rN`).
 */
#include "sh2.h"

extern void FUN_060ba324(u32 arg);

/* ROM 0x060BA2DC */
// @func 0x060BA2DC DECOMPILED
u32 FUN_060ba2dc(u32 a, u32 b)
{
    return (a << 3) + (a << 4) + b;
}

/* ROM 0x060BA2EE */
// @func 0x060BA2EE DECOMPILED
u32 FUN_060ba2ee(u32 a0, u8 *a1)
{
    return a1[(a0 << 2) + (a0 << 3) + 11];
}

/* ROM 0x060BA302 */
// @func 0x060BA302 DECOMPILED
u32 FUN_060ba302(u32 a0, u8 *a1)
{
    return a1[(a0 << 3) + (a0 << 4) + 11];
}

/* ROM 0x060BA318 */
// @func 0x060BA318 DECOMPILED
void FUN_060ba318(void)
{
    FUN_060ba324(0x00FFFFFFu);
}
