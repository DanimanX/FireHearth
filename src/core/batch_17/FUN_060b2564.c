/* ROM 0x060B2564 */
// @func 0x060B2564 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u8 *);
extern s32 FUN_060b7a5a(u32, u8 *, u8 *);
extern s32 FUN_060b7878(u32, u32);

/* Builds a request record in a 24-byte frame: the argument is spilled at
 * sp+4, FUN_060b7a48 clears the 16-byte block at sp+16, its first byte is set
 * to 2, and FUN_060b7a5a(0, &block, &tail) submits it. A non-zero result is
 * returned as-is (`mov r0,r4` then the rts delay slot copies r4 to r0);
 * otherwise the masked word at sp+8 (0x00FFFFFF from pool 0x060B2600) and the
 * saved argument go to FUN_060b7878 and its result is returned.
 *
 * Note: the audit size (0x4E) stops right after the `jsr` at 0x060B25B0; the
 * real body continues through the delay slot at 0x060B25B2 and the epilogue
 * up to 0x060B25BC, and both paths are transcribed here. */
s32 FUN_060b2564(u32 a)
{
    u8 buf[24];
    s32 r;

    *(vu32 *)(buf + 4) = a;
    FUN_060b7a48(buf + 16);
    buf[16] = 2;

    r = FUN_060b7a5a(0, buf + 16, buf + 8);
    if (r != 0)
        return r;

    return FUN_060b7878(*(vu32 *)(buf + 8) & 0x00FFFFFFu,
                        *(vu32 *)(buf + 4));
}
