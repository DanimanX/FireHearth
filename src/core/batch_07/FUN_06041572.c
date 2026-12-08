/* ROM 0x06041572 */
// @func 0x06041572 DECOMPILED
#include "sh2.h"

/* Initialises the head of a structure: two 0xFFFF halfwords, bytes 0 and
 * 0x7F at +4/+5, and two zero words at +16/+20. Bytes +6..+15 and +22.. are
 * untouched, so the offsets are written explicitly instead of using a struct
 * whose middle fields would be guessed. The second word store is the `rts`
 * delay slot. r0 only carries the constants, so nothing meaningful is
 * returned. */
void FUN_06041572(u8 *p)
{
    *(volatile u16 *)(p + 0)  = 0xFFFF;
    *(volatile u16 *)(p + 2)  = 0xFFFF;
    *(volatile u8  *)(p + 4)  = 0;
    *(volatile u8  *)(p + 5)  = 0x7F;
    *(volatile u32 *)(p + 16) = 0;
    *(volatile u32 *)(p + 20) = 0;
}
