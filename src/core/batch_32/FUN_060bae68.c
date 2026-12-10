/* ROM 0x060BAE68 */
// @func 0x060BAE68 DECOMPILED
#include "sh2.h"

extern s32 FUN_060bb338(s32 size, s32 *obj);
extern void FUN_060bb34a(s32 *obj);

/* Allocates or resizes a buffer within the object, then finalizes. */
void FUN_060bae68(s32 *obj)
{
    s32 field_44;
    s32 field_12;
    s32 field_32;
    s32 *linked;
    s32 alloc_size;
    s32 result;

    field_44 = obj[0x11];
    field_12 = obj[0x03];

    if (field_44 > 1) {
        linked = (s32 *)field_12;
        field_12 = linked[2];
        alloc_size = obj[0x08];
        result = alloc_size;
    } else {
        field_12 = obj[0x03];
        field_32 = obj[0x08];
        linked = (s32 *)field_12;
        alloc_size = linked[2] - field_32;
        result = FUN_060bb338(alloc_size, obj);
        if (alloc_size >= 0) {
            result = FUN_060bb338(alloc_size, obj);
        }
    }

    FUN_060bb34a(obj);
}
