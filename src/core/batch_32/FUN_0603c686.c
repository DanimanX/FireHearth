/* ROM 0x0603C686 */
// @func 0x0603C686 DECOMPILED
#include "sh2.h"

#define G_060A4D0C (*(u8 *)0x060A4D0C)
#define G_060BFC32 (*(u8 *)0x060BFC32)
#define G_060BFBC8 (*(u16 *)0x060BFBC8)
#define G_060BFBC6 (*(u16 *)0x060BFBC6)
#define G_060BFBC4 (*(u16 *)0x060BFBC4)
#define G_060BFBC2 (*(u16 *)0x060BFBC2)
#define G_060BFBCA (*(u16 *)0x060BFBCA)

/* Reads a mode byte from HIGH_WORK_RAM and permutes five 16-bit
   parameters into output slots based on the mode value. */
void FUN_0603c686(u16 param_a, u16 param_b, u16 param_c, u16 param_d, u16 param_e)
{
    u8 mode_byte;
    u8 mode_value;

    mode_byte = G_060A4D0C;
    G_060BFC32 = mode_byte;

    mode_value = G_060BFC32;

    if (mode_value == 0) {
        G_060BFBC2 = param_a;
        G_060BFBC4 = param_b;
        G_060BFBC6 = param_c;
        G_060BFBC8 = param_d;
        G_060BFBCA = param_e;
    } else if (mode_value == 1) {
        G_060BFBC2 = param_a;
        G_060BFBC4 = param_d;
        G_060BFBC6 = param_e;
        G_060BFBC8 = param_b;
        G_060BFBCA = param_c;
    } else if (mode_value == 2) {
        G_060BFBC2 = param_c;
        G_060BFBC4 = param_d;
        G_060BFBC6 = param_e;
        G_060BFBC8 = param_a;
        G_060BFBCA = param_b;
    }
}
