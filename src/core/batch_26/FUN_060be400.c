/* ROM 0x060BE400 */
// @func 0x060BE400 DECOMPILED
#include "sh2.h"

/* Builds a five-byte command packet on the stack and dispatches it:
 *
 *   FUN_060b7a48(buf);            -- r4 = frame + 16 (`add #16,r4` in the
 *                                    `jsr` delay slot); see
 *                                    src/core/batch_05/FUN_060b7a48.c
 *   buf[0] = 70;                  -- `mov #70,r3`, 0x46
 *   buf[1] = (u8)arg2;            -- 0x060BE422 `mov.l @(12,r15),r3`
 *   buf[2] = (u8)arg3;            -- 0x060BE430 `mov.l @r15,r2`
 *   buf[3] = (u8)arg4;            -- 0x060BE438 `mov.l @(8,r15),r2`
 *   buf[4] = (u8)arg1;            -- 0x060BE442 `mov.l @(4,r15),r2`
 *   FUN_060b7a5e(64, buf);        -- r5 = frame + 16, r4 = 64 in the `jsr`
 *                                    delay slot (FUN_060b7a5e takes the
 *                                    command and the buffer)
 *
 * The four argument words are spilled by the prologue (`mov.l r4,@(4,r15)`,
 * `mov.l r5,@(12,r15)`, `mov.l r6,@r15`, `mov.l r7,@(8,r15)`), which fixes the
 * mapping above.  Only their low bytes are stored. */
extern void FUN_060b7a48(u8 *buf);
extern u32 FUN_060b7a5e(u32 cmd, u8 *buf);

void FUN_060be400(u32 a1, u32 a2, u32 a3, u32 a4)
{
    u8 buf[8];

    FUN_060b7a48(buf);
    buf[0] = 70;
    buf[1] = (u8)a2;
    buf[2] = (u8)a3;
    buf[3] = (u8)a4;
    buf[4] = (u8)a1;
    FUN_060b7a5e(64, buf);
}
