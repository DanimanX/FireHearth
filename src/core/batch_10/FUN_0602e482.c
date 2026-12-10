/* ROM 0x0602E482 */
// @func 0x0602E482 DECOMPILED
#include "sh2.h"

extern void sys_pop_vblank_handlers(void);
extern void FUN_0600ae10(void);

#define G_060C3568 (*(volatile u8  *)0x060C3568)
#define G_060C3556 (*(volatile u16 *)0x060C3556)

/* Sets bit 2 of the byte flag 0x060C3568, sets bit 6 of the word flag
 * 0x060C3556 (mask 0xFFBF then OR 0x40, i.e. one read-modify-write), calls
 * sys_pop_vblank_handlers and tail-jumps to FUN_0600ae10 (`jmp @r3` with `lds.l
 * @r15+,pr` in the delay slot). Both calls take no arguments. */
void FUN_0602e482(void)
{
    G_060C3568 |= 4;
    G_060C3556 = (G_060C3556 & 0xFFBFu) | 0x40u;
    sys_pop_vblank_handlers();
    FUN_0600ae10();
}
