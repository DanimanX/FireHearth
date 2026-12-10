/* ROM 0x0602798A */
// @func 0x0602798A DECOMPILED
#include "sh2.h"

/* Unpacks up to 33 5-byte records from 0x0609C138 into 5-halfword entries in
 * slot 0 or slot 1 of the table at 0x0609CA1A (stride 330 bytes per slot),
 * stopping at the first entry whose third field is zero and counting valid
 * entries in 0x0609CCAE[slot]. Also sets 0x0609CCB2 to 8 or 16 depending on
 * the flag byte at 0x060A14E1 + arg0 * 76. */
void FUN_0602798a(s16 arg0)
{
    s16 slot;
    s16 offset;
    volatile s16 *count_ptr;
    u8 *src;
    volatile s16 *dst;
    s16 i;

    if (*(volatile s8 *)(0x060A14E1UL + (s16)(arg0 * 76)) == 0) {
        *(volatile s16 *)0x0609CCB2 = 8;
    } else {
        *(volatile s16 *)0x0609CCB2 = 16;
    }

    if (arg0 == 4) {
        slot = 1;
        offset = *(volatile s16 *)0x0609C218;
    } else {
        slot = 0;
        offset = 0;
    }

    count_ptr = (volatile s16 *)0x0609CCAE + slot;
    *count_ptr = 0;

    src = (u8 *)0x0609C138;
    dst = (volatile s16 *)(0x0609CA1AUL + (s16)(slot * 330));

    for (i = 0; i < 33; i++) {
        dst[0] = (s16)(u16)*src++;
        dst[1] = (s16)(u16)*src++;
        dst[2] = (s16)(u16)*src++;
        dst[3] = (s16)(u16)*src++;
        dst[4] = (s16)((u16)*src++ + offset);

        if (dst[2] == 0) {
            break;
        }
        *count_ptr = (s16)(*count_ptr + 1);
        dst += 5;
    }
}
