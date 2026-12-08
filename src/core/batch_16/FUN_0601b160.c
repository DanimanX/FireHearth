/* ROM 0x0601B160 */
// @func 0x0601B160 DECOMPILED
#include "sh2.h"

extern s32 FUN_0601b20a(u32);

/* State machine for one object: the byte at 0x0609AC3B selects the arm.
 *   pool[0x0601B238] = 0x0609AC3B  state byte (r6)
 *   pool[0x0601B23C] = 0x0609AC3A  countdown byte (r5)
 *   pool[0x0601B240] = 0x0000FFFE  mask used by `and r7,r1` / `and r7,r2`
 *   pool[0x0601B248] = 0x060A1448  tested with `tst #1`
 *   pool[0x0601B244] = 0x060A144C  tested with `tst #3`
 *   pool[0x0601B24C] = 0x0609AC3C  byte cleared when the countdown runs out
 *   pool[0x0601B234] (16-bit) = 0x0080  offset into the argument's word
 * States -2, -1 and 0 tail-jump to FUN_0601b20a (`bra 0x0601B20A`, r4
 * unchanged); state 1 stamps 90/2 and falls through into state 2; every other
 * value returns 0.  State 2 decrements the countdown (`mov.b`, then `exts.b`
 * to test it), keeps the object's word bit 1 in step with 0x060A1448 while a
 * positive countdown remains and clears both bytes when it expires. */
#define G_0609AC3A (*(u8 *)0x0609AC3A)
#define G_0609AC3B (*(u8 *)0x0609AC3B)
#define G_0609AC3C (*(u8 *)0x0609AC3C)
#define G_060A1448 (*(u32 *)0x060A1448)
#define G_060A144C (*(u32 *)0x060A144C)

s32 FUN_0601b160(u32 obj)
{
    u32 state = G_0609AC3B;
    u16 *word;
    s8 count;

    switch (state) {
    case 0xFE:
    case 0xFF:
    case 0:
        return FUN_0601b20a(obj);
    case 1:
        G_0609AC3A = 90;
        G_0609AC3B = 2;
        /* fall through */
    case 2:
        break;
    default:
        return 0;
    }

    word = (u16 *)(obj + sh2_rd16(0x0601B234));

    count = (s8)(u8)(G_0609AC3A - 1);
    G_0609AC3A = (u8)count;
    if (count > 0) {
        if ((G_060A144C & 3) != 0)
            return 0;
        if ((G_060A1448 & 1) != 0)
            *word = (u16)(*word & 0xFFFE) | 1;
        else
            *word = (u16)(*word & 0xFFFE);
        return 0;
    }

    *word = (u16)(*word & 0xFFFE);
    G_0609AC3B = 0;
    G_0609AC3C = 0;
    return 0;
}
