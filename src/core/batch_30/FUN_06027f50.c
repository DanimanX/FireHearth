/* ROM 0x06027F50 */
// @func 0x06027F50 DECOMPILED
#include "sh2.h"

/* Table lookup guarded by a probe.
 *   The incoming word is spilled (`mov.w r4,@r15`, so only the low half is
 *   used), then FUN_0601DBAE (pool 0x06027F98) is called with the word
 *   literal 0x06027F88 = 0x03D7; a non-zero result returns 0 (`mov #0,r0`).
 *   Otherwise:
 *     `muls.w r3,r2`   r3 = 52, r2 = (s16)idx -> MACL
 *     `sts macl,r0` / `exts.w r0,r0`: the offset is (s16)((s16)idx * 52)
 *     `mov.b @(r0,r1),r0` with r1 = 0x06068B3B (pool 0x06027F9C): loads a
 *     signed byte and leaves it sign-extended in r0.
 * `macl` is saved/restored around the call even though the helper's result
 * is not a multiply.  Returns 0 or the sign-extended byte. */
extern u32 FUN_0601dbae(u32 a);

s32 FUN_06027f50(u32 idx)
{
    s32 off;

    if (FUN_0601dbae(0x03D7) != 0)
        return 0;

    off = (s16)((s16)idx * 52);
    return (s32)(s8)*(u8 *)(0x06068B3B + off);
}
