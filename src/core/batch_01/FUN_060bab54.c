/* ROM 0x060BAB54 */
// @func 0x060BAB54 MATCHING
// Byte-exact with modern sh-elf-gcc 13 (`make verify`). Hitachi SHC
// chooses a different scratch register here, so `make verify SHC=1`
// reports DIFFERS for this one function.
#include "sh2.h"

/* Exchange a 32-bit field at offset 0x14 (word index 5) of the object in r4:
 * load the old value into r0, then store the new one (r5) over it in the delay
 * slot of `rts`. Returns the previous value. */
u32 FUN_060bab54(u32 *object, u32 value)
{
    u32 old = object[5];

    object[5] = value;
    return old;
}
