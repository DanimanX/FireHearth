/* ROM 0x0600B3E0 */
// @func 0x0600B3E0 DECOMPILED
#include "sh2.h"

extern void FUN_0600b3ec(void);

/* Guard: when the flag byte at p+0x7E is set, control continues into the
 * shared body at 0x0600B3F0, which FUN_0600b3ec also reaches; otherwise the
 * function returns. Written as a conditional tail call — the callee does not
 * touch pr, so returning through it preserves our caller's return address. */
void FUN_0600b3e0(u32 p)
{
    if (*(volatile u8 *)(p + 0x7E)) {
        FUN_0600b3ec();
    }
}
