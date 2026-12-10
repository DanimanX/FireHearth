/* ROM 0x06040562 */
// @func 0x06040562 DECOMPILED
#include "sh2.h"

extern void FUN_0603f720(void);
extern void FUN_0604020a(void *param);
extern void FUN_06005b24(void);

#define G_060A6960 (*(u8 *)0x060A6960)
#define G_060A6961 (*(u8 *)0x060A6961)
#define G_060A695C (*(u16 *)0x060A695C)
#define G_060BFBB8 (*(u8 *)0x060BFBB8)
#define G_060A48F9 (*(u8 *)0x060A48F9)
#define G_060A13D2 (*(u16 *)0x060A13D2)
#define G_060A4928 (*(u32 *)0x060A4928)
#define G_060BFC49 (*(u8 *)0x060BFC49)

void FUN_06040562(void *param)
{
    u8 loop_counter;
    u8 flag_byte;
    u8 check_byte;
    u8 status_byte;
    u16 temp_word;
    u16 derived_value;

    FUN_0603f720();
    FUN_0604020a(param);

    loop_counter = 0;
    G_060A6960 = 0;
    G_060A6961 = 0;

    derived_value = ((u16 *)((u8 *)param + 8))[0] - 23;
    G_060A695C = derived_value;

    derived_value = ((u16 *)((u8 *)param + 10))[0] - 1;
    ((u16 *)((u8 *)param + 2))[0] = derived_value;

    do {
        check_byte = G_060A48F9;
        if (check_byte == 0) {
            flag_byte = ((u8 *)param)[3];
            if (flag_byte != 0) {
                FUN_06005b24();
                status_byte = G_060BFBB8;
                if (status_byte != 0) {
                    if (G_060A4928 == 0) {
                        goto exit_loop;
                    }
                    if (G_060BFC49 == 0) {
                        goto exit_loop;
                    }
                }
            }
        }
        temp_word = G_060A13D2;
        loop_counter++;
    } while (loop_counter != temp_word);

exit_loop:
    G_060A6960 = 0xFF;
    ((u8 *)param)[1] = G_060BFC49;
    ((u8 *)param)[2] = 0;
}
