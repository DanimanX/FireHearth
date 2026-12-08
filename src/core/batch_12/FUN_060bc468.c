/* ROM 0x060BC468 */
// @func 0x060BC468 DECOMPILED
#include "sh2.h"

extern void FUN_060b25bc(u32 value, u32 *out);

/* Reads a 3-byte value in two steps: first a full word through
 * FUN_060b25bc(0, &buf), then the routine is called again with the top byte
 * of that word (the mov.b @r4,r4 / extu.b pair).  The result is the low 24
 * bits of the updated word. */
u32 FUN_060bc468(void)
{
    u32 buf;

    FUN_060b25bc(0, &buf);
    FUN_060b25bc((u32)*(volatile u8 *)&buf, &buf);

    return buf & 0x00FFFFFF;
}
