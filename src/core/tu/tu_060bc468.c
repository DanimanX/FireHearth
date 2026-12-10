/* Translation unit tu_060bc468 (0x060BC468..0x060BC4CC, 100 bytes)
 *
 * CD/status 24-bit reader (FUN_060bc468) and driver open/usage-counter
 * routine (FUN_060bc48e) sharing the literal pool at 0x060BC4C0..0x060BC4CC.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060bc468 (38B): PARTIAL 82% (exact size and instructions; SHC 5.0
 *     schedules the jsr target pool loads earlier than the 1996 ROM)
 *   - FUN_060bc48e (50B): CLOSE 100% (all 24 insns identical; only r1/r3
 *     vs r3/r2 in the counter-clamp store)
 */
#include "sh2.h"

extern void FUN_060b25bc(u32 value, void *out);

typedef struct {
    u8  pad0[48];
    s32 open_flag;
    s32 pad1;
    s32 counter;
} T_060C47F8_Ctx;

#define G_060C47F8 (*(T_060C47F8_Ctx * volatile *)0x060C47F8)

/* ROM 0x060BC468 */
// @func 0x060BC468 DECOMPILED
u32 FUN_060bc468(void)
{
    struct {
        u8 a;
        u8 b[3];
    } buf;

    FUN_060b25bc(0, &buf);
    FUN_060b25bc(*(u8 *)&buf, &buf);

    return (*(u32 *)&buf) & 0x00FFFFFF;
}

/* ROM 0x060BC48E */
// @func 0x060BC48E DECOMPILED
s32 FUN_060bc48e(void)
{
    if (G_060C47F8->open_flag == 1)
        return -5;
    G_060C47F8->open_flag = 1;
    G_060C47F8->counter++;
    if (G_060C47F8->counter < 0)
        G_060C47F8->counter = 0;
    return G_060C47F8->counter;
}
