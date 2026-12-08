/* ROM 0x060BB278 */
// @func 0x060BB278 DECOMPILED
#include "sh2.h"

/* The accessor table at 0x060C5960 (`mov.l 0x60bb330`): 12-byte entries, the
 * third word of each entry (+8) is the handler for a pointer region. The
 * image initialises it with 0x060BAF2C, 0x060BB0C2, 0x060BB0F0 and
 * 0x060BB140; entry 3 sits at 0x060C5984, so 0x060C598C is the fixed handler
 * the `mov.l 0x60bb32c` path loads.
 *
 * The selector is the word at +56 of the object; only the value 4 is special
 * (return 1 when the sign bit of the word at *(obj+16)+12 is clear, else 0).
 *
 * Otherwise the pointer word at obj+16 is dereferenced (`mov.l @r5,r5` in the
 * `bf/s` delay slot, so it happens on both paths) and masked with 0x0FFFFFFF.
 * Regions [0x00200000,0x00300000) and [0x02000000,0x05900000) use the fixed
 * entry-3 handler; anything else indexes the 12-byte table with the selector
 * truncated to a byte (`exts.b` both for the selector and the scaled offset).
 * Both handlers receive the live (masked address, value) pair and their result
 * is the return value (the `jmp` is a tail call).
 *
 * The audit size (0x5C) ends at the second dispatch block, which is reached
 * from the `bf`/`bt` at 0x060BB2C4/0x060BB2CA and lives at 0x060BB2D4. */
#define TABLE_060C5960 0x060C5960u
#define HANDLER_060C598C (*(vu32 *)0x060C598C)

s32 FUN_060bb278(u32 *obj)
{
    u32 sel = obj[14];
    u32 ptr = obj[4];
    u32 v = *(vu32 *)ptr;
    u32 a;
    u32 fn;

    if (sel == 4)
        return (*(volatile s32 *)(ptr + 12) >= 0) ? 0 : 1;

    a = v & 0x0FFFFFFFu;

    if ((a >= 0x00200000u && a < 0x00300000u) ||
        (a >= 0x02000000u && a < 0x05900000u))
        return ((s32 (*)(u32, u32))HANDLER_060C598C)(a, v);

    fn = *(vu32 *)(TABLE_060C5960 + (u32)(s32)(s8)(12 * (s8)sel) + 8);
    return ((s32 (*)(u32, u32))fn)(a, v);
}
