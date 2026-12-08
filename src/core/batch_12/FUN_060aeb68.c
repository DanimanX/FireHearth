/* ROM 0x060AEB68 */
// @func 0x060AEB68 DECOMPILED
#include "sh2.h"

/* Resets the state block at 0x060C54F8: one 16-bit word and six 32-bit
 * words are cleared, 0x060C54FC gets 1 (enabled / frame 0), and the last
 * word of the block (0x060C3BC0) is cleared too.  No arguments. */
void FUN_060aeb68(void)
{
    *(volatile u16 *)0x060C54F8 = 0;
    *(volatile u32 *)0x060C54FC = 1;
    *(volatile u32 *)0x060C5500 = 0;
    *(volatile u32 *)0x060C5504 = 0;
    *(volatile u32 *)0x060C5508 = 0;
    *(volatile u32 *)0x060C550C = 0;
    *(volatile u32 *)0x060C5510 = 0;
    *(volatile u32 *)0x060C3BC0 = 0;
}
