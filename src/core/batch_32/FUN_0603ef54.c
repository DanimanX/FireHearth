/* ROM 0x0603EF54 */
// @func 0x0603EF54 DECOMPILED
#include "sh2.h"

#define G_060A4D16 (*(u16 *)0x060A4D16)
#define G_060A13D2 (*(u16 *)0x060A13D2)

extern void FUN_0603f182(void);
extern void FUN_0603f15c(u16);
extern void FUN_0603f2d4(void);
extern void FUN_0603f092(void);
extern void FUN_0603f0ba(void);
extern void FUN_0602d42c(void);
extern void FUN_060aeb48(u16, u16, u16, void *);
extern void FUN_060043da(void);
extern void FUN_0602d184(u16, u16, u16, u16);
extern void FUN_0602d316(void);

void FUN_0603ef54(void)
{
    u16 counter;
    u16 loop_count;
    u16 step_size;
    u16 flags;
    u16 state;
    u16 bit_test;
    u16 adjusted_index;

    counter = 0;
    G_060A4D16 = 0;

    FUN_0603f182();
    FUN_0603f15c(1);
    FUN_0603f15c(G_060A4D16);
    FUN_0603f2d4();
    FUN_0603f092();

    loop_count = 96;
    step_size = *(u16 *)0x0603F030;
    bit_test = 8;
    flags = *(u16 *)0x0603F032;

    do {
        FUN_060aeb48(loop_count, step_size, bit_test, (void *)0x0602D42C);
        FUN_060043da();

        state = G_060A13D2;

        if (!(state & bit_test)) {
            if (G_060A4D16 > 0) {
                FUN_0602d42c();
                FUN_0603f0ba();
                G_060A4D16 = G_060A4D16 - 1;
                FUN_0603f15c(G_060A4D16);
                FUN_0603f2d4();
                FUN_0603f092();
            }
        } else {
            if (!(state & 4)) {
                if (G_060A4D16 < 6) {
                    FUN_0602d42c();
                    FUN_0603f0ba();
                    G_060A4D16 = G_060A4D16 + 1;
                    FUN_0603f15c(G_060A4D16);
                    FUN_0603f2d4();
                    FUN_0603f092();
                }
            }
        }

        if (state & loop_count) {
            FUN_0602d42c();
            adjusted_index = G_060A4D16 + step_size;
            FUN_0602d184(G_060A4D16, 0, flags, adjusted_index);
        }

        FUN_0602d316();

        state = G_060A13D2;
        if (!(flags & state)) {
            if (state & 16) {
                continue;
            }
        }

        FUN_0602d42c();
    } while (0);
}
