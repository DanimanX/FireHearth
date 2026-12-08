/* ROM 0x060AA840 */
// @func 0x060AA840 DECOMPILED
#include "sh2.h"

/* One-shot controller initialisation, guarded by bit 0 of the odd byte
 * address 0x20100063 (pool 0x060AA888 = 0x20100063 when read as a dword).
 *
 *   mov.b @r5,r3 / extu.b r3,r3 / and #1 / cmp/eq #1
 *       -> already initialised: `rts` with `mov #1,r0`, i.e. return 1.
 *   otherwise `mov #1,r4 / extu.b r4,r4 / mov.b r4,@r5` writes 1 there, then
 *   copies three bytes from 0x060C0C93 (pool 0x060AA8FC) to the byte
 *   registers at 0x20100001, 0x20100003 and 0x20100005
 *   (`mov.l 0x060AA900,r2 = 0x20100001`, two `add #2,r2` steps), and finally
 *   writes 16 to 0x2010001F (`mov #16,r3`, `add #26,r2` from 0x20100005).
 *   `mov #0,r0` before the `rts` is the return value 0.
 * The body does not fit the 58-byte symbol size: the real code continues at
 * 0x060AA88C (the `bf` target) and ends with the `rts` at 0x060AA8B0; the
 * dword at 0x060AA888 is the pool slot for 0x20100063. */
#define G_20100063 (*(volatile u8 *)0x20100063)
#define G_20100001 (*(volatile u8 *)0x20100001)
#define G_20100003 (*(volatile u8 *)0x20100003)
#define G_20100005 (*(volatile u8 *)0x20100005)
#define G_2010001F (*(volatile u8 *)0x2010001F)
#define G_060C0C93 0x060C0C93u

u32 FUN_060aa840(void)
{
    if ((G_20100063 & 1) == 1)
        return 1;
    G_20100063 = 1;
    G_20100001 = *(volatile u8 *)G_060C0C93;
    G_20100003 = *(volatile u8 *)(G_060C0C93 + 1);
    G_20100005 = *(volatile u8 *)(G_060C0C93 + 2);
    G_2010001F = 16;
    return 0;
}
