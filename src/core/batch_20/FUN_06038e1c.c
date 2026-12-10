/* ROM 0x06038E1C */
// @func 0x06038E1C DECOMPILED
#include "sh2.h"

#define G_060A4930 (*(volatile u8 *)0x060A4930)

/* Copies eleven words from 0x060A8FEC onto the stack, then republishes one
 * 4-byte entry of that copy at 0x060A47DA.
 *
 *   `sub #-44,r15` reserves 44 bytes = 11 words, filled by eleven
 *   `mov.l @r3,r1 / mov.l r1,@r2` pairs with r3 = 0x060A8FEC.
 *   idx = *(u8 *)0x060A4930;                     (`mov.b @r6,r2`, extu
 *                                                 happens implicitly: the
 *                                                 byte is multiplied by 4)
 *   *(u16 *)0x060A47DA = w[idx*4 + 0];           (`mov.w @r2,r1`)
 *   *(u16 *)0x060A47DC = w[idx*4 + 2];           (`mov.w @(2,r0),r0`)
 *
 * Both reads are `mov.w`, i.e. sign-extended before the store, and the two
 * stores reuse the same stack pointer base. The frame is released in the
 * `rts` delay slot (`add #44,r15`). */
void FUN_06038e1c(void)
{
    union {
        u32 w[11];
        u16 h[22];
    } buf;
    u16 *entry;
    u32 i;

    for (i = 0; i < 11; i++)
        buf.w[i] = *(volatile u32 *)(0x060A8FEC + i * 4);

    entry = &buf.h[(u32)G_060A4930 * 2];

    *(volatile u16 *)0x060A47DA = (u16)(s32)(s16)entry[0];
    *(volatile u16 *)0x060A47DC = (u16)(s32)(s16)entry[1];
}
