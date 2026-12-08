/* ROM 0x0604E2AC */
// @func 0x0604E2AC DECOMPILED
#include "sh2.h"

/* Initialises a freshly allocated object: tag byte, three sub-structures and a
 * run of enable bytes.
 *
 * Evidence:
 *   pool 0x0604E340 = 0x06007F60 is called first and its r0 becomes r14, the
 *   object base used for every access.
 *   `mov #10,r0` / `mov.b r0,@(12,r14)` sets byte 12 to 10.
 *   pool 0x0604E324 = 0x0600B006 is called with r4 = base+20 (the `add #20,r4`
 *   sits in the jsr delay slot).
 *   pool 0x0604E34C = 0x0600B07C is called with r4 = base+20, r5 =
 *   `mov.w 0x604e310` = 0x0200, r6 = r7 = 0, and pool 0x0604E348 =
 *   0x06081B04 pushed as the fourth argument.
 *   pool 0x0604E350 = 0x0600B432 is called with r4 = base+40.
 *   `mov.w 0x604e312` = 0xE000 is sign-extended and stored with `mov.l
 *   r3,@(60,r14)`, i.e. *(u32*)(base+60) = 0xFFFFE000.
 *   `mov.w 0x604e314` = 0x0089 gives the run: the `mov #1,r4` byte is written
 *   at base+0x89, +0x8C, +0x8D, +0x8E, +0x8F, +0x90, +0x91 (the `add` chain
 *   steps +3, +1, +1, +1, +1, +1), and the final `add #2` with r3 = 0 writes
 *   0 at base+0x93. */
extern u32 FUN_06007f60(void);
extern void FUN_0600b006(void *p);
extern void FUN_0600b07c(void *p, u32 a, u32 b, u32 c);
extern void FUN_0600b432(void *p);

void FUN_0604e2ac(void)
{
    u8 *p = (u8 *)FUN_06007f60();

    p[12] = 10;
    FUN_0600b006(p + 20);
    FUN_0600b07c(p + 20, 0x0200, 0, 0x06081B04u);
    FUN_0600b432(p + 40);

    *(u32 *)(p + 60) = 0xFFFFE000u; /* mov.w #0xE000, sign-extended */

    p[0x89] = 1;
    p[0x8C] = 1;
    p[0x8D] = 1;
    p[0x8E] = 1;
    p[0x8F] = 1;
    p[0x90] = 1;
    p[0x91] = 1;
    p[0x93] = 0;
}
