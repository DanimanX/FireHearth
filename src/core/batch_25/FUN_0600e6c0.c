/* ROM 0x0600E6C0 */
// @func 0x0600E6C0 DECOMPILED
#include "sh2.h"

extern void FUN_060af91c(u32 a);

/* Selected entry: byte index in High Work RAM and the word table whose
 * entries are byte offsets. */
#define G_060A4834 (*(u8 *)0x060A4834)

/* Start offset for the pair of calls (mov.w pool word at 0x0600E772). */
#define G_0600E772 (*(u16 *)0x0600E772)

/* Calls FUN_060af91c() for 256 consecutive addresses.  r14 starts at the
 * word at 0x0609AB80 truncated to a signed byte index (`mov.b` then `shll`,
 * so index*2) and sign-extended by `mov.w`; r13 counts by two because each
 * pass makes two calls (`jsr` for r14, `add #1,r14`, `jsr` again, then
 * `add #1,r14` in the bf/s delay slot).  The loop ends when the zero-extended
 * r13 reaches the limit word 0x0100, i.e. after 128 passes. */
void FUN_0600e6c0(void)
{
    s32 base = (s16)*(const u16 *)(0x0609AB80 + (s8)G_060A4834 * 2);
    s32 i;

    for (i = 0; i < (s16)G_0600E772; i += 2) {
        FUN_060af91c((u32)(base + i));
        FUN_060af91c((u32)(base + i + 1));
    }
}
