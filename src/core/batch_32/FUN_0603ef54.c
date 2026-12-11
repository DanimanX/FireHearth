/* ROM 0x0603EF54 */
// @func 0x0603EF54 DECOMPILED
#include "sh2.h"

#define G_060A4D16 (*(s16 *)0x060A4D16)
#define G_060A13D2 (*(u16 *)0x060A13D2)

extern void FUN_0603f182(s16);
extern void FUN_0603f15c(s16);
extern void FUN_0603f2d4(void);
extern void FUN_0603f092(void);
extern void FUN_0603f0ba(void);
extern void FUN_0602d42c(void);
extern void FUN_060aeb48(void);
extern void FUN_060043da(void);
extern void FUN_0602d184(s16, s16, s16);
extern void FUN_0602d316(void);

void FUN_0603ef54(void)
{
    u16 state;

    G_060A4D16 = 0;

    FUN_0603f182(1);
    FUN_0603f15c(G_060A4D16);
    FUN_0603f2d4();
    FUN_0603f092();

    do {
        FUN_060aeb48();
        FUN_060043da();

        if ((G_060A13D2 & 8) && G_060A4D16 > 0) {
            FUN_0602d42c();
            FUN_0603f0ba();
            G_060A4D16--;
            FUN_0603f15c(G_060A4D16);
            FUN_0603f2d4();
            FUN_0603f092();
        } else if ((G_060A13D2 & 4) && G_060A4D16 < 6) {
            FUN_0602d42c();
            FUN_0603f0ba();
            G_060A4D16++;
            FUN_0603f15c(G_060A4D16);
            FUN_0603f2d4();
            FUN_0603f092();
        }

        if (G_060A13D2 & 96) {
            FUN_0602d42c();
            FUN_0602d184(G_060A4D16 + 2999, 128, 0);
        }

        FUN_0602d316();

        state = G_060A13D2;
    } while (!(state & 128) && !(state & 16));

    FUN_0602d42c();
}
