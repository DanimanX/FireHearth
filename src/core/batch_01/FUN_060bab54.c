/* ROM 0x060BAB54 */
// @func 0x060BAB54 MATCHING
#include "sh2.h"

/* Exchange a 32-bit field at offset 0x14 of the object in r4:
 * load the old value into r0, then store the new one (r5) over it in the delay
 * slot of `rts`. Returns the previous value.
 *
 * Verified byte-identical under both Hitachi SHC 5.0r32 (-optimize=1 -speed)
 * and modern sh-elf-gcc 13. */
typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
} Obj_060bab54;

u32 FUN_060bab54(Obj_060bab54 *o, u32 value)
{
    u32 old = o->f14;

    o->f14 = value;
    return old;
}
