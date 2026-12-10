/* Translation unit tu_060aeb48 (0x060AEB48..0x060AEBB0, 104 bytes)
 *
 * Sound-CPU handshake (FUN_060aeb48) and state-block reset (FUN_060aeb68)
 * sharing the 8-word literal pool at 0x060AEB90..0x060AEBB0.
 *
 * Under Hitachi SHC 5.0r32 (-optimize=1 -speed):
 *   - FUN_060aeb48 (32B): PARTIAL 67% (SHC 5.0 sinks the 0x060C5508 and
 *     0x060C550C pool loads into the taken branch rather than hoisting
 *     them to function entry)
 *   - FUN_060aeb68 (38B): PARTIAL 66% (SHC 5.0 folds constant offsets
 *     between adjacent addresses into add #12/add #16 instead of 8
 *     independent literal-pool loads)
 */
#include "sh2.h"

#define G_060C54F8 (*(volatile u16 *)0x060C54F8)
#define G_060C54FC (*(volatile u32 *)0x060C54FC)
#define G_060C5500 (*(volatile u32 *)0x060C5500)
#define G_060C5504 (*(volatile u32 *)0x060C5504)
#define G_060C5508 (*(volatile u32 *)0x060C5508)
#define G_060C550C (*(volatile u32 *)0x060C550C)
#define G_060C5510 (*(volatile u32 *)0x060C5510)
#define G_060C3BC0 (*(volatile u32 *)0x060C3BC0)

/* ROM 0x060AEB48 */
// @func 0x060AEB48 DECOMPILED
void FUN_060aeb48(void)
{
    if (G_060C5500 == 0)
        return;

    G_060C5508 = 1;
    while (G_060C5508 != 0)
        ;
    while (G_060C550C != 0)
        ;
}

/* ROM 0x060AEB68 */
// @func 0x060AEB68 DECOMPILED
void FUN_060aeb68(void)
{
    G_060C54F8 = 0;
    G_060C54FC = 1;
    G_060C5500 = 0;
    G_060C5504 = 0;
    G_060C5508 = 0;
    G_060C550C = 0;
    G_060C5510 = 0;
    G_060C3BC0 = 0;
}
