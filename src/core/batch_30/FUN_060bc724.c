/* ROM 0x060BC724 */
// @func 0x060BC724 DECOMPILED
#include "sh2.h"

/* Opens a device channel through the control block at *(u32 *)0x060C47F8.
 *   b = *(u32 *)0x060C47F8 (pool 0x060BC7A8)
 *   if (*(u32 *)(b + 808) != 0) return -1;   (word literal 0x060BC7A4 =
 *                                             0x0328, `rts`/`mov #-1,r0`)
 *   if (*(u32 *)(b + 52) != 0xFFFFFFFF) return -5;   (`cmp/eq #-1` /
 *                                                     `rts`/`mov #-5,r0`)
 *   *(u32 *)(b + 52)  = arg1;
 *   *(u32 *)(b + 808) = 1;
 *   *(u32 *)(b + 812) = arg1;     (r0 = 808 then `add #4,r0` twice)
 *   *(u32 *)(b + 816) = arg2;
 *   *(u32 *)(b + 820) = arg3;
 *   FUN_060BD1B0(sp);             (pool 0x060BC7A8 region: 0x060BD1B0 is the
 *                                  `bsr` target, r4 = r15, a 4-byte local)
 *   return 0.
 * The ROM re-reads the block pointer before every store; no call intervenes,
 * so a single loaded base is equivalent. */
extern void FUN_060bd1b0(u32 p);

s32 FUN_060bc724(u32 a, u32 b, u32 c)
{
    u32 base;
    u32 local;

    base = *(u32 *)0x060C47F8;
    if (*(u32 *)(base + 808) != 0)
        return -1;
    if (*(u32 *)(base + 52) != 0xFFFFFFFFu)
        return -5;

    *(u32 *)(base + 52) = a;
    *(u32 *)(base + 808) = 1;
    *(u32 *)(base + 812) = a;
    *(u32 *)(base + 816) = b;
    *(u32 *)(base + 820) = c;

    FUN_060bd1b0((u32)&local);
    return 0;
}
