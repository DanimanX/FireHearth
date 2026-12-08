/* ROM 0x060BA690 */
// @func 0x060BA690 DECOMPILED
#include "sh2.h"

/* Pumps one step of a byte-stream reader.
 *
 *   ctx[3]++ / ctx[4] is the position/limit pair, ctx[0] the source handle,
 *   ctx[1] the buffer, ctx[2] a word cleared when the stream ends, and *status
 *   the error word.
 *
 *   c = (u8)FUN_060ba5b0(ctx);      -- returns the next pending byte
 *   if (*status != 0) return 0;
 *   if (c != 0) return c;
 *   ctx[3] += 1;
 *   if (ctx[3] >= ctx[4]) return c;             -- `cmp/ge r3,r2` / `bf`
 *   r = FUN_060b4c60(ctx[0], ctx[1], 1, 0x800);
 *   if (r == 0x800) {                           -- end of stream
 *       ctx[2] = 0;
 *       c = (u8)FUN_060ba5b0(ctx);
 *       if (*status != 0) return 0;
 *       return c;
 *   }
 *   if (r < 0) *status = -1; else *status = r;
 *   return 0;
 *
 * The constants come from the inline half at 0x060BA742 (0x0800) and the
 * `mov #1,r5` before the call; ctx fields are word accesses at +0, +4, +8,
 * +12 and +16, hence the u32 array. */
extern u32 FUN_060ba5b0(u32 *ctx);
extern s32 FUN_060b4c60(s32 a, s32 b, s32 c, s32 d);

s32 FUN_060ba690(u32 *ctx, u32 *status)
{
    u32 c;
    s32 r;

    c = FUN_060ba5b0(ctx);
    if (*status != 0)
        return 0;
    if (c != 0)
        return (s32)c;
    ctx[3] += 1;
    if (ctx[3] >= ctx[4])
        return 0;
    r = FUN_060b4c60((s32)ctx[0], (s32)ctx[1], 1, 0x800);
    if (r == 0x800) {
        ctx[2] = 0;
        c = FUN_060ba5b0(ctx);
        if (*status != 0)
            return 0;
        return (s32)c;
    }
    if (r < 0)
        *status = 0xFFFFFFFFu;
    else
        *status = (u32)r;
    return 0;
}
