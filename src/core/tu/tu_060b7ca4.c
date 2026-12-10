/* Translation unit tu_060b7ca4 (0x060B7CA4..0x060B7CE4, 64 bytes)
 *
 * Sega CD library helpers (including unlisted 0x060B7CB2) sharing a
 * literal pool at 0x060B7CD8..0x060B7CE4.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060b7ca4 (10B): CLOSE 100% (same 5 insns and pool words; SHC 5.0
 *     picks r2 instead of reusing r3 for the second store)
 *   - FUN_060b7cae  (4B): MATCHING (byte-identical)
 */
#include "sh2.h"

extern void FUN_060b7c68(s16 code);

/* ROM 0x060B7CA4 */
// @func 0x060B7CA4 DECOMPILED
void FUN_060b7ca4(u32 a, u32 b)
{
    *(u32 *)0x060C5574 = a;
    *(u32 *)0x060C5578 = b;
}

/* ROM 0x060B7CAE */
// @func 0x060B7CAE MATCHING
void FUN_060b7cae(void)
{
}

/* ROM 0x060B7CB2 (unlisted in symbols.txt) */
void FUN_060b7cb2(u8 **handle, s32 mode)
{
    u8 *p = *handle + 0x34;
    if (mode == 2) {
        FUN_060b7c68(0x0801);
    }
    *(s32 *)(p + 0x9C) = mode;
}
