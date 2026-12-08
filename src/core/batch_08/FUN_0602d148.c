/* ROM 0x0602D148 */
// @func 0x0602D148 DECOMPILED
#include "sh2.h"

#define G_0609E1B8 (*(volatile u8 *)0x0609E1B8)  /* source selector */
#define G_060A4920 (*(volatile u32 *)0x060A4920) /* destination handle */

extern void FUN_060b4d90(u32, u32, u32, u32);

/* Upload request: picks the source buffer (0x2609D1B8 when the selector byte
 * is set, 0x2609D9B8 otherwise) and tail-calls FUN_060b4d90 with
 * (handle, 1, source, 0x0800). The "1" is a mode/flags argument, 0x800 a
 * length/stride; both are literal operands, not derived values. */
void FUN_0602d148(void)
{
    u32 src = (G_0609E1B8 != 0) ? 0x2609D1B8 : 0x2609D9B8;

    FUN_060b4d90(G_060A4920, 1, src, 0x0800);
}
