/* ROM 0x06036AAE */
// @func 0x06036AAE DECOMPILED
#include "sh2.h"

extern u32 FUN_06006664(u32, u32);
extern void FUN_06055f78(u32, u32, u32);
extern void FUN_06007ac8(u32, u32, u32);

/* Two ways of submitting a buffer, selected by the mode word:
 *
 *  - modes 0x0401 and 0x0601 (`mov.w` pool words at 0x06036AF6/0x06036AF8)
 *    take the block at *(p+68)-16 through FUN_06006664(q, 0) and then copy
 *    (*(p+64)+16) bytes from p + (*(p+64)+16) into the result; the result is
 *    returned.
 *  - any other mode copies through FUN_06007ac8 with both the mode and q
 *    halved by `shar` (arithmetic -- the pointers are signed addresses), the
 *    same source, and returns 0x25F00000 + mode (pool 0x06036C24).
 *
 * The pool at 0x06036B24..0x06036B2A sits in the middle of the function; the
 * audit size (0x6C) stops just before the pool, the second path and the
 * epilogue continue at 0x06036B2C..0x06036B53. */
u32 FUN_06036aae(u8 *p, u32 mode)
{
    u32 q = *(vu32 *)(p + 68) - 16;
    u32 src = (u32)p + (*(vu32 *)(p + 64) + 16);

    if (mode == 0x0401 || mode == 0x0601) {
        u32 r = FUN_06006664(q, 0);

        FUN_06055f78(r, src, *(vu32 *)(p + 68) - 16);
        return r;
    }

    FUN_06007ac8((u32)((s32)mode >> 1), (u32)((s32)q >> 1), src);
    return 0x25F00000u + mode;
}
