/* ROM 0x06024E94 */
// @func 0x06024E94 DECOMPILED
#include "sh2.h"

extern void FUN_0600b006(u32 obj, u32 table);

/* Same shape as FUN_06024e86, with the other word table: r4 = caller's
 * pointer + 0x14, r5 = 0x060A78E0, tail-jump to FUN_0600b006 (`jmp @r3`; the
 * `add #4,r15` delay slot drops the saved r4). */
void FUN_06024e94(u32 obj)
{
    FUN_0600b006(obj + 0x14, 0x060A78E0u);
}
