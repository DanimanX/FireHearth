/* ROM 0x0600D19E */
// @func 0x0600D19E MATCHING
#include "sh2.h"

/* Opposite 8-way direction lookup (0<->1, 2<->3, 4<->7, 5<->6).
 *
 * Verified byte-identical under Hitachi SHC 5.0r32 (-optimize=1 -speed). */
s32 mkr_opposite_dir(s8 dir)
{
    switch (dir) {
    case 0: return 1;
    case 1: return 0;
    case 3: return 2;
    case 2: return 3;
    case 4: return 7;
    case 5: return 6;
    case 6: return 5;
    case 7: return 4;
    }
}
