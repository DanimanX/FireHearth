/* ROM 0x0600CB8A */
// @func 0x0600CB8A MATCHING
#include "sh2.h"

/* Checks bit 0 of byte +0x5D in the sub-object at +0x6C, returning 0 if null.
 *
 * Verified byte-identical under Hitachi SHC 5.0r32 (-optimize=1 -speed). */
typedef struct {
    u8 pad[93];
    s8 f5d;
} Sub_0600cb8a;

typedef struct {
    u8 pad[108];
    Sub_0600cb8a *f6c;
} Obj_0600cb8a;

s32 FUN_0600cb8a(Obj_0600cb8a *o)
{
    Sub_0600cb8a *s = o->f6c;

    if (s != 0)
        return s->f5d & 1;
    return 0;
}
