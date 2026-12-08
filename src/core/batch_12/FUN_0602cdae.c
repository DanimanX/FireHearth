/* ROM 0x0602CDAE */
// @func 0x0602CDAE DECOMPILED
#include "sh2.h"

/* Two handshakes with a transfer engine: 0x0606B974 and 0x0606B978 each hold
 * a pointer to a byte register.  Wait until bit 0 of the first register
 * clears, command 1 to it and 3 to the second register, then wait again for
 * the first one to go idle.  Both pointers are reloaded every iteration
 * (mov.l @r5,r2 inside the loop), hence the double indirection. */
#define G_0606B974 (*(volatile u8 **)0x0606B974)
#define G_0606B978 (*(volatile u8 **)0x0606B978)

void FUN_0602cdae(void)
{
    while ((*G_0606B974 & 1) != 0)
        ;

    *G_0606B974 = 1;
    *G_0606B978 = 3;

    while ((*G_0606B974 & 1) != 0)
        ;
}
