/* ROM 0x060AEB48 */
// @func 0x060AEB48 DECOMPILED
#include "sh2.h"

#define G_060C5500 (*(volatile u32 *)0x060C5500)   /* request word      */
#define G_060C5508 (*(volatile u32 *)0x060C5508)   /* ack word 1        */
#define G_060C550C (*(volatile u32 *)0x060C550C)   /* ack word 2        */

/* Sound-CPU handshake: if a request is pending, raise the kick word and then
 * spin on the two acknowledge words until both read zero. Each test re-reads
 * the cell, so all three globals are volatile. */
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
