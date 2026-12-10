/* Translation unit tu_060aa734 (0x060AA734..0x060AA7E4, 176 bytes)
 *
 * Byte-strided copy helpers sharing the 9-word literal pool at
 * 0x060AA7C0..0x060AA7E4.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060aa734 (56B): DECOMPILED (70% of 27 insns; identical loop body,
 *     SHC 5.0 loop inversion and constant-address offset folding)
 *   - FUN_060aa76c (82B): DECOMPILED (57% of 41 insns; SHC 5.0 loop inversion,
 *     constant-address offset folding, and @(2,r1) addressing)
 */
#include "sh2.h"

#define G_060C0C9C (*(u8  *)0x060C0C9C)
#define G_060C0CA4 (*(u32 *)0x060C0CA4)
#define G_060C0CB0 (*(u32 *)0x060C0CB0)
#define G_060C0CB8 (*(u8 **)0x060C0CB8)
#define G_060C0CBC (*(u8  *)0x060C0CBC)
#define G_060C0CC0 (*(u8 **)0x060C0CC0)
#define G_060C0CC4 (*(u8 **)0x060C0CC4)
#define G_060C0CF4 (*(u8 **)0x060C0CF4)
#define G_060C0D08 (*(u8  *)0x060C0D08)

/* ROM 0x060AA734 */
// @func 0x060AA734 DECOMPILED
void FUN_060aa734(u8 *end)
{
    G_060C0CC0 = G_060C0CB8;
    G_060C0CC4 = G_060C0CB8;
    G_060C0CBC = 1;

    while (G_060C0CF4 < end) {
        *G_060C0CC4 = *G_060C0CF4;
        G_060C0CC4 += 1;
        G_060C0CF4 += 2;
    }
}

/* ROM 0x060AA76C */
// @func 0x060AA76C DECOMPILED
void FUN_060aa76c(void)
{
    u32 i;

    for (i = 0; i < G_060C0D08; i++) {
        *(u8 *)(G_060C0CB0 + (G_060C0C9C + 2) * G_060C0CA4 + i + 2) =
            *(G_060C0CC0 + G_060C0CBC * i);
    }
}
