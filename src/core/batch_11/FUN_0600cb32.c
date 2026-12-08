/* ROM 0x0600CB32 */
// @func 0x0600cb32 DECOMPILED
#include "sh2.h"

/* Pointer cell in work RAM; the value is a 0x24-byte record. */
#define G_060A481C (*(volatile u32 *)0x060A481C)

extern void FUN_0600cb56(u32, u32, u32, u32);

/* Passes the two coordinates pairs (fields +0x1C/+0x20) of the global record
 * and of its own argument to FUN_0600cb56. The stack slot the original
 * pushes at entry is dead (drained two instructions later), so it is not
 * modelled. The tail `bra` lands on FUN_0600cb56, so this is a tail call. */
void FUN_0600cb32(u8 *arg)
{
    volatile u8 *g = (volatile u8 *)G_060A481C;

    FUN_0600cb56(*(volatile u32 *)(g + 0x1C), *(volatile u32 *)(g + 0x20),
                 *(volatile u32 *)(arg + 0x1C), *(volatile u32 *)(arg + 0x20));
}
