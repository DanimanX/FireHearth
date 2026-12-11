/* ROM 0x060BE4B8 */
// @func 0x060be4b8 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(void);
extern void FUN_060b7a5e(void);

/* Builds a 3-field command in a 16-byte frame (the block starts at r15+8)
 * and sends it:
 *
 *   frame[1] = a;  frame[0] = b;      -- `mov.l r4,@(4,r15)` / `mov.l r5,@r15`
 *   FUN_060b7a48(frame + 8);          -- r4 = r15+8 in the `jsr` delay slot
 *   buf[0] = 72;                      -- `mov #72,r3` / `mov.b r3,@r2`
 *   buf[1] = (u8)a;                   -- `extu.b r3,r3` from [r15+4]
 *   buf[4] = (u8)b;                   -- `extu.b r2,r0` from [r15]
 *   FUN_060b7a5e(64, buf + 8);        -- `mov #64,r4`, r5 = r15+8
 * (buf == frame + 8, so buf[1] is frame offset 9 and buf[4] is offset 12.)
 * frame[0] and frame[1] are never read again.  Nothing is returned. */
typedef struct {
    u16 w[4];
} CmdBuf_060be4b8;

#define FN_060B7A48 ((void (*)(CmdBuf_060be4b8 *))(void *)FUN_060b7a48)
#define FN_060B7A5E ((u32 (*)(u32, CmdBuf_060be4b8 *))(void *)FUN_060b7a5e)

void FUN_060be4b8(u32 a, u32 b)
{
    CmdBuf_060be4b8 buf;

    FN_060B7A48(&buf);

    ((u8 *)&buf)[0] = 72;
    ((u8 *)&buf)[1] = (u8)a;
    ((u8 *)&buf)[4] = (u8)b;

    FN_060B7A5E(64, &buf);
}
