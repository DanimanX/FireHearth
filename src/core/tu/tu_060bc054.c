/* Translation unit tu_060bc054 (0x060BC054..0x060BC0DA, 134 bytes)
 *
 * Stream/handle wrapper helpers sharing the literal pool at
 * 0x060BC0BC..0x060BC0CC.
 *
 * Retail was built with an older/unoptimized library configuration that spills
 * incoming r4/r5 arguments to stack slots even when not reloaded, and places
 * the shared literal pool between the early-return and success paths of
 * FUN_060bc0a2 (0x060BC0BA..0x060BC0CC).
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060bc054 (18B): DECOMPILED (89%; omits retail's 8-byte arg spill).
 *   - FUN_060bc066 (60B): DECOMPILED (69%; omits retail's 4-byte arg spill).
 *   - FUN_060bc0a2 (38B): DECOMPILED (58%; symbol size 0x26 stops inside the
 *     shared pool at 0x060BC0C8, before the success tail at 0x060BC0CC..0x060BC0D8).
 */
#include "sh2.h"

extern void FUN_060bc89c(u32 value, s32 state);
extern u32  FUN_060bc5f6(u32 field_0c, u32 field_1c);
extern u32  FUN_060bce2a(void);
extern s32  FUN_060bc48e(void);

/* ROM 0x060BC054 */
// @func 0x060BC054 DECOMPILED
void FUN_060bc054(u32 *p, u32 value)
{
    FUN_060bc89c(value, (s32)p[7]);
}

/* ROM 0x060BC066 */
// @func 0x060BC066 DECOMPILED
u32 FUN_060bc066(u32 *obj)
{
    if (FUN_060bc5f6(obj[3], obj[7]) != 0)
        return 0;

    if (FUN_060bce2a() != 0)
        return 0;

    return 1;
}

/* ROM 0x060BC0A2 */
// @func 0x060BC0A2 DECOMPILED
u32 FUN_060bc0a2(u32 *obj)
{
    s32 handle = FUN_060bc48e();

    if (handle < 0)
        return 0;

    obj[7] = (u32)handle;
    return 1;
}
