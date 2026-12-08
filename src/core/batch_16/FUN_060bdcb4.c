/* ROM 0x060BDCB4 */
// @func 0x060BDCB4 DECOMPILED
#include "sh2.h"

extern void FUN_060b7a48(u32 *);
extern s32 FUN_060bdd00(u32 *, u32 *);

/* Converts the record's first field and writes the masked dword back.
 *   r4 (the record) is spilled to the frame at +0; the frame is 20 bytes.
 *   pool[0x060BDCF4] = 0x060B7A48  called with r15 + 12 (`add #12,r4` in the
 *                                  jsr delay slot)
 *   `mov #83,r3` / `mov.b r3,@r2` stamps 0x53 into the byte at r15 + 12
 *   FUN_060bdd00 is called with r4 = r15 + 12 (delay slot) and r5 = r15 + 4
 *   r1 = *(u32 *)(r15 + 4) is copied into *(u32 *)r4 (the saved argument),
 *   then masked with pool[0x060BDCFC] = 0x00FFFFFF
 *   r0 = the callee's result (`mov r4,r0` sits in the `rts` delay slot). */
s32 FUN_060bdcb4(u32 *rec)
{
    u32 frame[5];
    s32 r;

    frame[0] = (u32)rec;
    FUN_060b7a48(&frame[3]);
    sh2_wr8((u32)&frame[3], 83);
    r = FUN_060bdd00(&frame[3], &frame[1]);
    *rec = frame[1];
    *rec = *rec & 0x00FFFFFFu;
    return r;
}
