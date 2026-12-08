/* ROM 0x060BDADC */
// @func 0x060bdadc DECOMPILED
#include "sh2.h"

/* Initialises a 64-byte frame as a descriptor and hands it to the renderer.
 *
 *   FUN_060bda9e(0);                       -- r4 = 0 in the `jsr` delay slot
 *   frame[13] = 0; frame[14] = 1; frame[15] = 15;
 *   FUN_060bd950(&frame[13]);              -- r4 = r15+52
 *   frame[3] = b;  frame[4] = a;  frame[5] = c;   -- from the [r15+8/+4/+0] save
 *   frame[6] = 1;  frame[7] = 1;
 *   frame[8] = 0x0800;                     -- `mov.w` literal at 0x060BDB48
 *   frame[9] = 0x0800 >> 2;                -- `shlr2 r3` = 0x0200
 *   frame[10] = 0;
 *   frame[12] = 0x02FF;                    -- `mov.w` literal at 0x060BDB4A
 *   FUN_060bd998(&frame[3], 0);            -- r4 = r15+12, r5 = 0
 *   FUN_060bda8c(0);
 *   *(u32 *)0x060C47FC = a;                -- `mov.l @(4,r15),r2`
 *   *(u32 *)0x060C4800 = c << 2;           -- `mov.l @r15,r2` / `shll2`
 *
 * frame[11] (+44) is never written.  Nothing is returned. */
extern void FUN_060bda9e(u32 index);
extern void FUN_060bd950(u32 *p);
extern void FUN_060bd998(u32 *p, u32 v);
extern void FUN_060bda8c(u32 index);

void FUN_060bdadc(u32 a, u32 b, u32 c)
{
    u32 frame[16];

    frame[1] = a;
    frame[2] = b;
    frame[0] = c;

    FUN_060bda9e(0);

    frame[13] = 0;
    frame[14] = 1;
    frame[15] = 15;
    FUN_060bd950(&frame[13]);

    frame[3] = b;
    frame[4] = a;
    frame[5] = c;
    frame[6] = 1;
    frame[7] = 1;
    frame[8] = 0x0800;
    frame[9] = 0x0800 >> 2;
    frame[10] = 0;
    frame[12] = 0x02FF;

    FUN_060bd998(&frame[3], 0);
    FUN_060bda8c(0);

    *(volatile u32 *)0x060C47FC = a;
    *(volatile u32 *)0x060C4800 = c << 2;
}
