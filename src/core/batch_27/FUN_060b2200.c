/* ROM 0x060B2200 */
// @func 0x060b2200 DECOMPILED
#include "sh2.h"

/* Builds a small command block in a 16-byte frame and sends it:
 *
 *   FUN_060b7a48(buf + 8);            -- initialise the block at r15+8
 *   buf[8]  = 112;                    -- `mov #112,r3`, byte store
 *   *(u32 *)(buf + 12) = arg2;        -- `mov.l @(4,r15),r3` / `mov.l r3,@(4,r2)`
 *   buf[12] = (u8)arg1;               -- `mov.l @r15,r2` / `extu.b r2,r0` /
 *                                        `mov.b r0,@(4,r3)`, overwriting the
 *                                        low byte of the word just stored
 *   FUN_060b7a5e(0x200, buf + 8);     -- literal at 0x060B2278 = 0x0200,
 *                                        r5 = r15+8 in the `jsr` delay slot
 * Nothing is returned. */
extern void FUN_060b7a48(void *dst);
extern u32 FUN_060b7a5e(u32 a, u32 b);

void FUN_060b2200(u32 a, u32 b)
{
    u8 buf[16];

    FUN_060b7a48(buf + 8);
    buf[8] = 112;
    *(u32 *)(buf + 12) = b;
    buf[12] = (u8)a;
    FUN_060b7a5e(0x0200, (u32)(buf + 8));
}
