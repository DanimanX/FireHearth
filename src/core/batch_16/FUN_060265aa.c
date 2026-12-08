/* ROM 0x060265AA */
// @func 0x060265AA DECOMPILED
#include "sh2.h"

/* The two helpers take their operands in r1 (dividend) and r0 (divisor) and
 * return in r0; FUN_06055958 computes the quotient, FUN_06055ab4 the
 * remainder (`add r4,r3` before the return). */
extern u32 FUN_06055958(u32 dividend, u32 divisor);
extern u32 FUN_06055ab4(u32 dividend, u32 divisor);

/* Formats the 16-bit cell at 0x060BFBCC into the tail of its own buffer:
 *   pool[0x060265FC] = 0x060BFBCC  buffer, r4
 *   pool[0x0602660C] = 0x06055958  quotient helper
 *   pool[0x06026610] = 0x06055AB4  remainder helper
 *   mov #10,r5 then `mov r5,r0` in each jsr delay slot -> divisor 10
 * Only the low byte of the value matters: `mov.w @r4,r1` reads the same cell
 * both times, so the two digits are value/10 and value%10, each biased by
 * '0' (0x30).  The final `mov.b r3,@(r0,r4)` with r0 = 17 and r3 = 0 is the
 * terminating NUL, executed in the `rts` delay slot; r0 = 17 is returned. */
u32 FUN_060265aa(void)
{
    u8 *buf = (u8 *)0x060BFBCC;
    u32 v;

    buf[10] = 'S';
    buf[11] = 'T';
    buf[12] = 'A';
    buf[13] = 'G';
    buf[14] = 'E';

    v = FUN_06055958(sh2_rd16(0x060BFBCC), 10) + 48;
    buf[15] = (u8)v;
    v = FUN_06055ab4(sh2_rd16(0x060BFBCC), 10) + 48;
    buf[16] = (u8)v;
    buf[17] = 0;

    return 17;
}
