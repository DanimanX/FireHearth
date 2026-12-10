/* ROM 0x06034A68 */
// @func 0x06034A68 DECOMPILED
#include "sh2.h"

extern void FUN_060311ac(s32 flag);
extern void FUN_0602c84c(s32 arg0, s32 arg1, s32 arg2);

#define G_06074430 (*(volatile u16 *)0x06074430)
#define G_0607AF8C (*(volatile u8 *)0x0607AF8C)
#define G_060A6CE8 ((volatile u32 *)0x060A6CE8)
#define G_060A49CA (*(volatile s16 *)0x060A49CA)
#define G_060A49CC (*(volatile s16 *)0x060A49CC)
#define G_060A49CE (*(volatile s16 *)0x060A49CE)
#define G_060A49D0 (*(volatile s16 *)0x060A49D0)
#define G_0607442E (*(volatile u16 *)0x0607442E)
#define G_060A49D2 (*(volatile s16 *)0x060A49D2)
#define G_060A49FC ((volatile s8 *)0x060A49FC)
#define G_060A49DC (*(volatile u8 *)0x060A49DC)

/* Advances the menu/dialog state machine stored at 0x060A49CA and 0x060A49CE,
 * dispatching FUN_060311ac / FUN_0602c84c as needed and logging entry/exit
 * trace markers to 0x060A6CE8. */
void FUN_06034a68(void)
{
    u8 idx;
    s16 state;
    s32 off;

    G_06074430 = 0x06C9U;
    idx = G_0607AF8C;
    G_0607AF8C = (u8)(idx + 1U);
    G_060A6CE8[idx] = 0x000206C9UL;

    if (G_060A49CA == 2) {
        switch (G_060A49CC) {
        case 0:
            G_060A49CA = 4;
            break;
        case 1:
            G_060A49CA = 3;
            break;
        case 2:
            G_060A49CA = 5;
            break;
        case 3:
            G_060A49CA = 6;
            break;
        default:
            break;
        }
    } else {
        state = G_060A49CE;
        if (state == 3) {
            FUN_060311ac((G_060A49D0 != 0) ? 1 : 0);
            G_0607442E = 0;
            G_060A49CE = 4;
            FUN_0602c84c(0, 4, 0);
        } else if (state == 6) {
            off = (s32)G_060A49D2 + (s32)G_0607442E;
            if (G_060A49FC[off] >= 0) {
                G_060A49CE = 7;
                G_060A49DC = 0;
            }
            FUN_0602c84c(0, 26, 0);
        }
    }

    G_06074430 = 0x06F9U;
    idx = G_0607AF8C;
    G_0607AF8C = (u8)(idx + 1U);
    G_060A6CE8[idx] = 0x000206F9UL;
}
