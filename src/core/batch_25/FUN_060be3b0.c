/* ROM 0x060BE3B0 */
// @func 0x060BE3B0 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u32 a);
extern s32 FUN_060b7a5a(u32 a, u32 b, u32 c);

/* Queues a two-byte command through the request block at sp+16.  The first
 * argument is kept at sp+4 and the output pointer at sp+0; FUN_060b7a48()
 * initialises the block, then its first byte is set to 69 (0x45, `mov #69`)
 * and the byte at +4 to the low byte of the argument (`extu.b`).  The request
 * itself goes through FUN_060b7a5a(0, sp+16, sp+8), whose return value is
 * kept in r4 and handed back in the rts delay slot; the byte it produced at
 * sp+9 is zero-extended and stored through the output pointer. */
s32 FUN_060be3b0(u32 a, u32 *out)
{
    u32 frame[6];              /* 24-byte request block, word aligned */
    u8 *buf = (u8 *)frame;
    s32 r;

    *(u32 *)(buf + 4) = a;
    FUN_060b7a48((u32)(buf + 16));
    buf[16] = 69;
    buf[20] = (u8)a;
    r = FUN_060b7a5a(0, (u32)(buf + 16), (u32)(buf + 8));
    *out = (u32)buf[9];
    return r;
}
