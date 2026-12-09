/* ROM 0x06009D4E */
// @func 0x06009D4E DECOMPILED
#include "sh2.h"

#define G_060A1448 (*(u32 *)0x060A1448)
#define G_060908F8 (*(u16 *)0x060908F8)

/* Processes a state byte at offset 17 of the context struct and updates
   a countdown word at offset 18, a pointer at offset 112, and a byte
   at offset 92. Returns a result code in r0. */
u32 FUN_06009d4e(u8 *ctx)
{
    u8 zero = 0;
    u8 result = 0;
    u8 state;
    u8 *ptr;
    u16 val;
    u8 tmp;

    state = ctx[17];

    if (state == 0) {
        result = 1;
        goto ret;
    }

    if (state == 1) {
        ptr = *(u8 **)(ctx + 112);
        val = *(u16 *)(ptr + 92);
        if (val & 7) {
            *(u16 *)(ctx + 18) = 60;
            tmp = ctx[17] + 1;
            ctx[17] = tmp;
            result = 1;
        } else {
            ctx[17] = 0;
            result = 0;
        }
        goto ret;
    }

    if (state == 2) {
        val = *(u16 *)(ctx + 18);
        val = val - 1;
        *(u16 *)(ctx + 18) = val;

        if ((s16)val >= 0) {
            ptr = (u8 *)G_060A1448;
            if ((G_060A1448 & 2) == 0) {
                val = *(u16 *)0x06009DF4;
                tmp = (u8)(-81);
            } else {
                val = *(u16 *)0x06009DF6;
                tmp = ctx[val];
            }
            ctx[val - 1] = tmp;
            result = 1;
        } else {
            val = *(u16 *)0x06009DF6;
            tmp = ctx[val];
            ctx[val - 1] = tmp;
            ctx[17] = 0;

            val = G_060908F8;
            val = val - 1;
            G_060908F8 = val;
            if ((u16)val == 0) {
                G_060908F8 = 0;
                result = 0;
            } else {
                result = 0;
            }
        }
        goto ret;
    }

    result = 0;

ret:
    return result;
}
