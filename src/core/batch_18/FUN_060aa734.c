/* ROM 0x060AA734 */
// @func 0x060AA734 DECOMPILED
#include "sh2.h"

/* Copies bytes from the buffer selected by 0x060C0CF4 to the one selected by
 * 0x060C0CC4 until the source pointer reaches `end`.
 *
 *   0x060C0CC0 = 0x060C0CB8   (`mov.l @r7,r3` / `mov.l r3,@r2`)
 *   0x060C0CC4 = 0x060C0CB8   (0x060C0CB8 is re-read at 0x060AA740)
 *   0x060C0CBC = 1            (`mov #1,r2`, byte store to 0x060C0CBC)
 *   loop test 0x060AA762: r3 = *(u32 *)0x060C0CF4, `cmp/hs r4,r3` / `bf`, i.e.
 *   continue while the source pointer is below `end` (unsigned compare, so the
 *   argument is an address).
 *   body 0x060AA74E: r2 = *(u32 *)0x060C0CC4, r3 = *(u32 *)0x060C0CF4,
 *   r1 = *(u8 *)r3, then `mov.b r1,@r2`; both cells are then read again, the
 *   destination advanced by one (`add #1,r3`) and the source by two
 *   (`add #2,r2`, in the delay slot of the `bra` that reaches the test), so the
 *   source strides over halfwords while the destination advances by bytes.
 * r0 is never set for the return value, so the routine is void; the `bra` at
 * 0x060AA74A jumps straight to the test, hence the while form. */
#define G_060C0CB8 (*(volatile u32 *)0x060C0CB8)
#define G_060C0CBC (*(volatile u8  *)0x060C0CBC)
#define G_060C0CC0 (*(volatile u32 *)0x060C0CC0)
#define G_060C0CC4 (*(volatile u32 *)0x060C0CC4)
#define G_060C0CF4 (*(volatile u32 *)0x060C0CF4)

void FUN_060aa734(u32 end)
{
    u32 src;
    u32 dst;

    G_060C0CC0 = G_060C0CB8;                /* mov.l @r7,r3 / mov.l r3,@r2 */
    G_060C0CC4 = G_060C0CB8;                /* mov.l @r7,r3 / mov.l r3,@r6 */
    G_060C0CBC = 1;                         /* mov #1,r2 / mov.b r2,@r3   */

    while (G_060C0CF4 < end) {              /* cmp/hs r4,r3 / bf */
        src = G_060C0CF4;                   /* mov.l @r5,r3      */
        dst = G_060C0CC4;                   /* mov.l @r6,r2      */
        *(volatile u8 *)dst = *(volatile u8 *)src;
        G_060C0CC4 = dst + 1;               /* add #1,r3 / mov.l r3,@r6 */
        G_060C0CF4 = src + 2;               /* add #2,r2 / mov.l r2,@r5 */
    }
}
