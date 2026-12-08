/* ROM 0x0603DF06 */
// @func 0x0603DF06 DECOMPILED
#include "sh2.h"

extern s32  FUN_0601dbae(u32 code);
extern void FUN_0603bdbc(s32 x, s32 y, s32 code);

#define G_060A4D5A (*(u16 *)0x060A4D5A)
#define G_060A4D5C (*(u16 *)0x060A4D5C)

/* Draws the three entry labels of a menu when their flags are set.
 *
 * FUN_0601dbae (pool 0x0603DF8C) is queried with the action codes 0x011B
 * (word literal 0x0603DF70), 111 and 258 (word literal 0x0603DF72); every
 * `cmp/eq #1` that matches calls the sprite helper at pool 0x0603DF7C =
 * 0x0603BDBC with
 *   x = (s16)0x060A4D5A + 8,
 *   y = (s16)0x060A4D5C + 16 / + 56 / + 96,
 *   code = 57 / 58 / 59.
 * The y words are loaded with `mov.w` (sign-extending) and then offset, hence
 * the casts.  The last call is a tail `jmp` after the frame is popped. */
void FUN_0603df06(void)
{
    if (FUN_0601dbae(0x011B) == 1)
        FUN_0603bdbc((s32)(s16)G_060A4D5A + 8, (s32)(s16)G_060A4D5C + 16, 57);

    if (FUN_0601dbae(111) == 1)
        FUN_0603bdbc((s32)(s16)G_060A4D5A + 8, (s32)(s16)G_060A4D5C + 56, 58);

    if (FUN_0601dbae(258) == 1)
        FUN_0603bdbc((s32)(s16)G_060A4D5A + 8, (s32)(s16)G_060A4D5C + 96, 59);
}
