/* ROM 0x060BC066 */
// @func 0x060BC066 DECOMPILED
#include "sh2.h"

extern u32 FUN_060bc5f6(u32 field_0c, u32 field_1c);
extern u32 FUN_060bce2a(u32 first_condition);

/* Runs two sub-tests against the object; yields 1 only when both report clear. */
u32 FUN_060bc066(u32 *obj)
{
    u32 condition;

    /* First sub-test: field at +12 together with the pointer stored at +28. */
    condition = FUN_060bc5f6(obj[3], obj[7]);
    if (condition & 1)
        return 0;

    /* Second sub-test, fed the outcome of the first one. */
    condition = FUN_060bce2a(condition);
    if (condition & 1)
        return 0;

    return 1;
}
