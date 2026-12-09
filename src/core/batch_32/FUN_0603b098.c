/* ROM 0x0603B098 */
// @func 0x0603B098 DECOMPILED
#include "sh2.h"

#define G_060A4CF8 (*(s16 *)0x060A4CF8)
#define G_060A4CF4 (*(u16 *)0x060A4CF4)
#define G_060A4CFA (*(s16 *)0x060A4CFA)

extern void FUN_0603afb4(void);
extern void FUN_0601d198(s16);

void FUN_0603b098(void)
{
    s16 zero = 0;
    s16 two = 2;
    s16 *counter_ptr;
    u16 *mode_ptr;
    u16 mode;
    s16 counter;
    s16 *table_base;
    s16 table_index;
    s16 table_value;
    s16 one = 1;
    s16 three = 3;
    u8 raw_index;
    s16 *result_ptr;

    counter_ptr = (s16 *)0x060A4CF8;
    mode_ptr = (u16 *)0x060A4CF4;
    mode = *mode_ptr;

    if (mode == 9) {
        counter = G_060A4CF8;
        counter = counter + 1;
        G_060A4CF8 = counter;
        if (counter <= two) {
            goto done;
        }
        G_060A4CF8 = zero;
    } else if (mode == 11) {
        counter = G_060A4CF8;
        counter = counter - 1;
        G_060A4CF8 = counter;
        if (counter < 0) {
            G_060A4CF8 = two;
        }
    }

done:
    FUN_0603afb4();
    FUN_0601d198(0);

    table_value = G_060A4CF8;

    result_ptr = (s16 *)0x060A4CFA;
    table_index = *result_ptr;

    if (table_index < one || table_index > three) {
        goto return_func;
    }

    raw_index = *(u8 *)((u8 *)counter_ptr + 1);
    table_base = (s16 *)0x060BFC4A;
    table_value = table_base[(raw_index * 5) + 6];

    if (table_index == 1) {
        if (table_value == 0) {
            G_060A4CFA = zero;
        }
    } else if (table_index == 2) {
        if (table_value > two) {
            goto return_func;
        }
        if (table_value == 0) {
            G_060A4CFA = zero;
        } else if (table_value == 1) {
            G_060A4CFA = one;
        }
    } else if (table_index == 3) {
        if (table_value > three) {
            goto return_func;
        }
        if (table_value == 0) {
            G_060A4CFA = zero;
        } else if (table_value == 1) {
            G_060A4CFA = one;
        } else if (table_value == 2) {
            G_060A4CFA = two;
        }
    }

return_func:
    return;
}
