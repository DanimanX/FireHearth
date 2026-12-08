/* ROM 0x0603EEA2 */
// @func 0x0603eea2 DECOMPILED
#include "sh2.h"

/* Display/controller bring-up.  The byte at 0x060BFC30 is copied into the
 * halfword at 0x060A4D14 (the store runs in the `bsr` delay slot), then
 * FUN_0603f22e is called with the incoming r4 (this routine does not set it
 * itself), followed by FUN_0603f182(0), FUN_0603f0e2(0x060A4D16,
 * 0x060A4D14), FUN_0603f2d4() and FUN_0603f092().
 *
 * The polling loop runs body-first:
 *   do { FUN_060aeb48(); FUN_060043da(); FUN_0603f310();
 *        v = *(u16 *)0x060A13D2; }
 *   while ((v & 0x80) == 0 && (v & 0x10) == 0);
 * (mask 0x0080 comes from the PC-relative literal at 0x0603EF00, 16 is
 * `mov #16,r3`).  The routine ends with `jmp @r2` to FUN_0602d42c. */
#define G_060BFC30 (*(volatile u8 *)0x060BFC30)
#define G_060A4D14 (*(volatile u16 *)0x060A4D14)
#define G_060A4D16 (*(volatile u16 *)0x060A4D16)
#define G_060A13D2 (*(volatile u16 *)0x060A13D2)

extern void FUN_0603f22e(u32 a);
extern void FUN_0603f182(u32 a);
extern void FUN_0603f0e2(u32 a, u32 b);
extern void FUN_0603f2d4(void);
extern void FUN_0603f092(void);
extern void FUN_060aeb48(void);
extern void FUN_060043da(void);
extern void FUN_0603f310(void);
extern void FUN_0602d42c(void);

void FUN_0603eea2(u32 arg)
{
    u16 v;

    G_060A4D14 = G_060BFC30;
    FUN_0603f22e(arg);
    FUN_0603f182(0);
    FUN_0603f0e2(G_060A4D16, G_060A4D14);
    FUN_0603f2d4();
    FUN_0603f092();

    do {
        FUN_060aeb48();
        FUN_060043da();
        FUN_0603f310();
        v = G_060A13D2;
    } while ((v & 0x80) == 0 && (v & 0x10) == 0);

    FUN_0602d42c();
}
