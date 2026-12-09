/* ROM 0x060B5B3E */
// @func 0x060B5B3E DECOMPILED
#include "sh2.h"

extern s32 FUN_060b553a(s32 value);
extern s32 FUN_060b5ae2(u32 *object);

/* Maps the incoming code onto a status value, writes that value into the
   object's status field at offset 8 and reports it through FUN_060b553a.
   Code 3 is only accepted when FUN_060b5ae2 confirms the object; an unknown
   code just marks the object with status 1 and returns 0. */
s32 FUN_060b5b3e(u32 *object, s32 code)
{
    s32 *status_field = (s32 *)((u8 *)object + 8);

    switch (code) {
    case 3:
        if (FUN_060b5ae2(object) == 1) {
            *status_field = -24;
            return FUN_060b553a(-24);
        }
        break;
    case 5:
        *status_field = -23;
        return FUN_060b553a(-23);
    case 6:
        *status_field = -2;
        return FUN_060b553a(-2);
    case 7:
        *status_field = -20;
        return FUN_060b553a(-20);
    case 8:
        *status_field = -1;
        return FUN_060b553a(-1);
    case 9:
        *status_field = -25;
        return FUN_060b553a(-25);
    default:
        *status_field = 1;
        break;
    }

    return 0;
}
