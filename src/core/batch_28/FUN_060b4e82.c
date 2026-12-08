/* ROM 0x060B4E82 */
// @func 0x060B4E82 DECOMPILED
#include "sh2.h"

/* Starts a transfer on the stream object at r4.
 *
 * A null object and one whose word at +4 is non-zero are rejected with
 * FUN_060b553a(-11) / FUN_060b553a(-16) as tail calls (the `bra` to that
 * function carries the register restores in its delay slot).  Otherwise the
 * remaining distance is computed as *(u32*)(object+32) minus the value
 * FUN_060b4a18(object) returns, and the smaller of that distance and the
 * second argument is handed to FUN_060b5a1a(object+12, length) (the
 * cmp/ge/bt picks the argument; both arms call with the same pointer).  The
 * object state words +4 and +8 are then set to 2 and 1, FUN_060b55ac(object)
 * runs, and the routine tail-calls FUN_060b553a(0).
 * r8 holds *(u32*)(object+12+20) across the FUN_060b4a18 call. */
extern s32 FUN_060b553a(s32 code);
extern s32 FUN_060b4a18(u32 *obj);
extern void FUN_060b5a1a(u8 *stream, u32 length);
extern void FUN_060b55ac(u32 *obj);

s32 FUN_060b4e82(u32 *obj, s32 limit)
{
    s32 distance;

    if (obj == 0)
        return FUN_060b553a(-11);
    if (obj[1] != 0)
        return FUN_060b553a(-16);

    distance = (s32)(*(u32 *)((u8 *)obj + 32) - FUN_060b4a18(obj));

    if (distance < limit)
        FUN_060b5a1a((u8 *)obj + 12, (u32)distance);
    else
        FUN_060b5a1a((u8 *)obj + 12, (u32)limit);

    obj[1] = 2;
    obj[2] = 1;
    FUN_060b55ac(obj);
    return FUN_060b553a(0);
}
