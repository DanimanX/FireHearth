/* Translation unit tu_060aa910 (0x060AA910..0x060AA95C, 76 bytes)
 *
 * Byte table writers sharing a 3-word literal pool (0x060C0C9C, 0x060C0CA4,
 * 0x060C0CB0) at 0x060AA950..0x060AA95C.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060aa910 (30B): DECOMPILED (60%; SHC 5.0 folds 0x060C0CB0 into
 *     `@(20,r3)` relative to 0x060C0C9C and uses indexed `mov.b r4,@(r0,r2)`).
 *   - FUN_060aa92e (32B): DECOMPILED (72%; SHC 5.0 folds 0x060C0CB0 into
 *     `@(20,r2)` and schedules `mov r4,r0` after `mul.l`).
 */
#include "sh2.h"

#define G_060C0C9C (*(u8  *)0x060C0C9C)
#define G_060C0CA4 (*(u32 *)0x060C0CA4)
#define G_060C0CB0 (*(u8 **)0x060C0CB0)

/* ROM 0x060AA910 */
// @func 0x060AA910 DECOMPILED
void FUN_060aa910(u8 v)
{
    G_060C0CB0[(G_060C0C9C + 2) * G_060C0CA4] = v;
}

/* ROM 0x060AA92E */
// @func 0x060AA92E DECOMPILED
void FUN_060aa92e(u8 v)
{
    G_060C0CB0[(G_060C0C9C + 2) * G_060C0CA4 + 1] = v;
}
