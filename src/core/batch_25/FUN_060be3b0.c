/* ROM 0x060BE3B0 */
// @func 0x060BE3B0 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(void *a);
extern s32 FUN_060b7a5a(u32 a, void *b, void *c);

/* Queues a two-byte command through the request block at sp+16.  The first
 * argument is kept at sp+4 and the output pointer at sp+0; FUN_060b7a48()
 * initialises the block, then its first byte is set to 69 (0x45, `mov #69`)
 * and the byte at +4 to the low byte of the argument (`extu.b`).  The request
 * itself goes through FUN_060b7a5a(0, sp+16, sp+8), whose return value is
 * kept in r4 and handed back in the rts delay slot; the byte it produced at
 * sp+9 is zero-extended and stored through the output pointer. */
s32 FUN_060be3b0(u32 a, u32 *out)
{
    struct { u8 b[8]; } req;
    struct { u8 b[8]; } resp;
    s32 r;

    FUN_060b7a48(&req);
    req.b[0] = 69;
    req.b[4] = (u8)a;
    r = FUN_060b7a5a(0, &req, &resp);
    *out = (u32)resp.b[1];
    return r;
}
