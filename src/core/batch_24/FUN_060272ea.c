/* ROM 0x060272EA */
// @func 0x060272EA NON_MATCHING
#include "sh2.h"

extern s32 FUN_06027150(u32 sel, u32 table, u32 raw);
/* FUN_06055B7C is the 32-step hardware-divide helper: it takes the divisor in
 * **r0** and the dividend in **r1** (`mov r0,r4` before the div1 chain, `rotcl
 * r1` for the quotient) and returns the remainder in r0.  Plain C cannot place
 * arguments in r0/r1, so the call below is written with ordinary arguments;
 * the semantics are exact but the register setup cannot be reproduced. */
extern u32 FUN_06055b7c(u32 divisor, u32 dividend);

/* Per-record accumulator advance, with the record selected by the high half of
 * the packed argument and the slot by its low half:
 *
 *   row  = u16(arg >> 16);  off = exts.w(row * 76)
 *   if (0x060A14E5[off] == 1)  acc = 0x060A16EC, back = 0x060A16E4
 *   else                       acc = 0x060A16F0, back = 0x060A16E8
 *   sum = *acc + *back
 *   table = *(u32 *)(0x0609BF5C + arg * 4)          (pool 0x06027490)
 *   step = FUN_06027150(2, table, sum) & 0xFFFF     (r4 = 2, r6 = sum)
 *   step *= 32                                      (shll2/shll2/shll)
 *   step -= FUN_06055b7c(step, *acc)                (divisor r0, dividend r1)
 *   if (*(u32 *)0x0609C114 > step + 16)             (pool 0x060274AC)
 *       *acc += step
 * The `muls.w r3,r0` with r3 = 76 plus the `exts.w` is why the row index is
 * truncated to a signed 16-bit offset.  The routine sets no return value, so
 * r0 is left holding whatever the last store used. */
void FUN_060272ea(u32 key)
{
    s32 row = (s16)(key >> 16);
    s32 off = (s16)(row * 76);
    u32 *acc;
    u32 *back;
    u32 sum;
    u32 table;
    u32 step;
    u32 rem;

    if (*((u8 *)0x060A14E5 + off) == 1) {
        acc = (u32 *)0x060A16EC;
        back = (u32 *)0x060A16E4;
    } else {
        acc = (u32 *)0x060A16F0;
        back = (u32 *)0x060A16E8;
    }

    sum = *acc + *back;
    table = *(u32 *)(0x0609BF5C + (key << 2));

    step = ((u32)FUN_06027150(2, table, sum) & 0xFFFFu) * 32;

    rem = FUN_06055b7c(step, *acc);
    step -= rem;

    if (*(u32 *)0x0609C114 > step + 16)
        *acc += step;
}
