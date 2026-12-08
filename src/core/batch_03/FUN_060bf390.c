/* ROM 0x060BF390 */
// @func 0x060BF390 MATCHING
// Byte-exact with Hitachi SHC 5.0r32 `-O1 -speed` (`make verify SHC=1`);
// neither GNU compiler in this repository reproduces it.
#include "sh2.h"

/* Busy-wait delay loop: `cmp/pl` + `bt` keeps looping while the counter is
 * still positive. */
void FUN_060bf390(s32 n)
{
    do {
        n--;
    } while (n > 0);
}
