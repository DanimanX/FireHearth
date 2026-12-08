/* ROM 0x060B5638 */
// @func 0x060B5638 DECOMPILED
#include "sh2.h"

extern void FUN_060baaf4(u32 p);
extern s32  FUN_060bb450(u32 p, u32 a, u32 b);

/* Initialises a 120-byte-ish object in two steps:
 *
 *   if (p == 0) return 0;
 *   FUN_060baaf4(p + 108);               (pool 0x060B56B0 = 0x060BAAF4; the
 *                                         `add #108,r4` is in the jsr delay)
 *   r = FUN_060bb450(p + 12, a, b);      (pool 0x060B56B4 = 0x060BB450, again
 *                                         the `add #12,r4` is in the delay)
 *   if (r == 0) return 0;
 *   *(u32 *)(p + 4) = 0;
 *   *(u32 *)(p + 8) = 0;
 *   return p;
 *
 * The two incoming values are spilled to the frame (+0 and +4) because the
 * first call is made before they are used.  The recorded size 0x4E stops at the
 * inline pool; the real epilogue ends at 0x060B568A. */
u8 *FUN_060b5638(u8 *p, u32 a, u32 b)
{
    s32 r;

    if (p == 0)
        return 0;

    FUN_060baaf4((u32)(p + 108));

    r = FUN_060bb450((u32)(p + 12), a, b);
    if (r == 0)
        return 0;

    *(u32 *)(p + 4) = 0;
    *(u32 *)(p + 8) = 0;

    return p;
}
