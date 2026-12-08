/* ROM 0x06039F52 */
// @func 0x06039F52 DECOMPILED
#include "sh2.h"

/* Resets the mode/state block and then conditionally restores two saved
 * values from the 0x060BFC31..33 shadow bytes:
 *
 *   *(u16 *)0x060A4CEC = 0;            -- r4 = 0 (`mov #0,r4`) is reused for
 *   *(u16 *)0x060A4CF4 = 0;               every store
 *   *(u16 *)0x060A4CF6 = 0;
 *   *(u8  *)0x060A48F3 = 0;
 *   *(u8  *)0x060A48F2 = 0;            -- both stores precede the call; the
 *   FUN_060397bc();                       second one is in its delay slot (r4
 *                                         is still 0)
 *   FUN_0603df90();
 *
 *   if (*(u32 *)0x060BFBB4 == 0 && *(u16 *)0x060A141A != 2)
 *       *(u8 *)0x060BFC49 = 5;
 *
 *   if (*(u32 *)0x060BFBB4 != 0) {
 *       *(u8 *)0x060A4D0B = *(u8 *)0x060BFC31;
 *       FUN_0603c64c(0x060BFBB4);      -- r4 is still the gate pointer
 *       *(u8 *)0x060A4D0C = *(u8 *)0x060BFC32;
 *       FUN_0603c686(0x060BFBB4);
 *       return FUN_0603c72c(*(u8 *)0x060BFC33);   -- `jmp @r3` tail call, pr
 *                                                    restored in its delay slot
 *   }
 *
 * The 0x060A4D0B/0x060A4D0C byte stores are in the `jsr` delay slots. */
extern void FUN_060397bc(void);
extern void FUN_0603df90(void);
extern void FUN_0603c64c(u32 p);
extern void FUN_0603c686(u32 p);
extern void FUN_0603c72c(u32 v);

#define G_060A4CEC (*(volatile u16 *)0x060A4CEC)
#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4)
#define G_060A4CF6 (*(volatile u16 *)0x060A4CF6)
#define G_060A48F3 (*(volatile u8 *)0x060A48F3)
#define G_060A48F2 (*(volatile u8 *)0x060A48F2)
#define G_060BFBB4 (*(volatile u32 *)0x060BFBB4)
#define G_060A141A (*(volatile u16 *)0x060A141A)
#define G_060BFC49 (*(volatile u8 *)0x060BFC49)
#define G_060BFC31 (*(volatile u8 *)0x060BFC31)
#define G_060BFC32 (*(volatile u8 *)0x060BFC32)
#define G_060BFC33 (*(volatile u8 *)0x060BFC33)
#define G_060A4D0B (*(volatile u8 *)0x060A4D0B)
#define G_060A4D0C (*(volatile u8 *)0x060A4D0C)

void FUN_06039f52(void)
{
    G_060A4CEC = 0;
    G_060A4CF4 = 0;
    G_060A4CF6 = 0;
    G_060A48F3 = 0;
    G_060A48F2 = 0;
    FUN_060397bc();
    FUN_0603df90();
    if (G_060BFBB4 == 0 && G_060A141A != 2)
        G_060BFC49 = 5;
    if (G_060BFBB4 != 0) {
        G_060A4D0B = G_060BFC31;
        FUN_0603c64c(0x060BFBB4u);
        G_060A4D0C = G_060BFC32;
        FUN_0603c686(0x060BFBB4u);
        FUN_0603c72c(G_060BFC33);
    }
}
