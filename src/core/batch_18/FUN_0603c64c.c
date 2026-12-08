/* ROM 0x0603C64C */
// @func 0x0603C64C DECOMPILED
#include "sh2.h"

/* Copies the mode byte at 0x060A4D0B into 0x060BFC31 and programs three
 * consecutive halfwords from it.
 *
 * The destination byte 0x060BFC31 is the dispatch key:
 *   mode 0: 0x060BFBBC = 64, 0x060BFBBE = 32, 0x060BFBC0 = 16 (the last store
 *           sits in the `bra` delay slot at 0x0603C674);
 *   mode 1: 0x060BFBBC = 16, 0x060BFBBE = 64, 0x060BFBC0 = 32;
 *   other:  nothing.
 * The three addresses come from the pools at 0x0603C70C (r5), 0x0603C708 (r6)
 * and 0x0603C704 (r7); the byte is re-read from its destination with
 * `mov.b @r4,r0` before the dispatch, so the value used is the one just
 * stored. No argument is read and r0 is never set, so the signature is
 * (void). */
#define G_060BFC31 (*(volatile u8  *)0x060BFC31)
#define G_060A4D0B (*(volatile u8  *)0x060A4D0B)
#define G_060BFBBC (*(volatile u16 *)0x060BFBBC)
#define G_060BFBBE (*(volatile u16 *)0x060BFBBE)
#define G_060BFBC0 (*(volatile u16 *)0x060BFBC0)

void FUN_0603c64c(void)
{
    u8 mode;

    G_060BFC31 = G_060A4D0B;                /* mov.b @r2,r3 / mov.b r3,@r4 */

    mode = G_060BFC31;                      /* mov.b @r4,r0 */
    if (mode == 0u) {                       /* cmp/eq #0,r0 */
        G_060BFBBC = 64;                    /* mov #64,r3, r5 = 0x060BFBBC */
        G_060BFBBE = 32;                    /* mov #32,r1, r6 = 0x060BFBBE */
        G_060BFBC0 = 16;                    /* mov #16,r3, r7 = 0x060BFBC0 */
    } else if (mode == 1u) {                /* cmp/eq #1,r0 */
        G_060BFBBC = 16;                    /* mov #16,r0 */
        G_060BFBBE = 64;                    /* mov #64,r3 */
        G_060BFBC0 = 32;                    /* mov #32,r1 */
    }
}
