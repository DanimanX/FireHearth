/* ROM 0x06030946 */
// @func 0x06030946 DECOMPILED
#include "sh2.h"

extern void FUN_06030a0c(void);
extern void FUN_06030a4a(u16);
extern void mkr_rand_next(void);

#define G_060A48C4 (*(u16 *)0x060A48C4)
#define G_060A48D2 (*(u16 *)0x060A48D2)
#define G_0606C902 (*(u16 *)0x0606C902)
#define G_0606C904 (*(u16 *)0x0606C904)
#define G_060B21E6 ((void (*)(void))0x060B21E6)

void FUN_06030946(void)
{
    u16 *ptr_a48c4;
    u16 *ptr_a48d2;
    u16 *ptr_6c902;
    u16 *ptr_6c904;
    u16 state_value;
    u16 counter;
    u16 temp;
    u16 arg;

    ptr_a48c4 = &G_060A48C4;
    ptr_a48d2 = &G_060A48D2;

    if (G_060A48C4 != G_060A48D2) {
        FUN_06030a0c();
        temp = G_060A48C4;
        ptr_a48d2 = &G_060A48D2;
        G_060A48D2 = temp;
    }

    arg = 0;
    FUN_06030a4a(G_060A48C4);

    ptr_6c902 = &G_0606C902;
    ptr_6c904 = &G_0606C904;
    state_value = G_0606C902;

    if (state_value == 0) {
        goto case_zero;
    }
    if (state_value == 1) {
        goto case_one;
    }
    if (state_value == 2) {
        goto case_two;
    }
    goto done;

case_zero:
    counter = G_0606C904;
    counter = counter - 1;
    G_0606C904 = counter;
    if ((s16)counter >= 0) {
        goto done;
    }
    counter = 9;
    temp = 1;
    G_0606C904 = counter;
    G_0606C902 = temp;
    goto done;

case_one:
    counter = G_0606C904;
    counter = counter - 1;
    G_0606C904 = counter;
    if ((s16)counter >= 0) {
        arg = 1;
        goto case_one_done;
    }
    counter = 3;
    temp = 2;
    G_0606C904 = counter;
    G_0606C902 = temp;
case_one_done:
    arg = G_060A48C4;
    FUN_06030a4a(arg);
    return;

case_two:
    counter = G_0606C904;
    counter = counter - 1;
    G_0606C904 = counter;
    if ((s16)counter >= 0) {
        goto case_two_done;
    }
    G_060B21E6();
    temp = 127;
    counter = G_0606C904;
    counter = counter & temp;
    counter = counter + 0;
case_two_done:
    arg = G_060A48C4;
    FUN_06030a4a(arg);
    return;

done:
    return;
}
