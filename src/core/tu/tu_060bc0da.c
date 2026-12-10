/* Translation unit tu_060bc0da (0x060BC0DA..0x060BC0FC, 34 bytes)
 *
 * Thin object-field forwarding thunks sharing a 2-word literal pool at
 * 0x060BC0F4..0x060BC0FC.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060bc0da (12B): PARTIAL 83% (exact 6 insns, registers, and pool
 *     word 0x060BC4F2; SHC 5.0 hoists mov.l pool,r3 to insn #0, and TU
 *     starts at 2-mod-4 in retail)
 *   - FUN_060bc0e6 (12B): PARTIAL 83% (exact 6 insns, registers, and pool
 *     word 0x060BC4CC; same scheduling order)
 */
#include "sh2.h"

#define CALL_060BC4F2 ((s32 (*)(u32))0x060BC4F2)
#define CALL_060BC4CC ((s32 (*)(u32))0x060BC4CC)

/* ROM 0x060BC0DA */
// @func 0x060BC0DA DECOMPILED
s32 FUN_060bc0da(u32 p)
{
    return CALL_060BC4F2(*(u32 *)(p + 0x1C));
}

/* ROM 0x060BC0E6 */
// @func 0x060BC0E6 DECOMPILED
s32 FUN_060bc0e6(u32 p)
{
    return CALL_060BC4CC(*(u32 *)(p + 0x1C));
}
